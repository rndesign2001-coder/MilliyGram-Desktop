/*
This file is part of MilliyGram Desktop,
an unofficial Telegram client based on Telegram Desktop.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#include "milliygram/mg_members.h"
#include "milliygram/mg_text.h"

#include "api/api_chat_participants.h"
#include "apiwrap.h"
#include "base/call_delayed.h"
#include "base/qt/qt_key_modifiers.h"
#include "base/unixtime.h"
#include "base/weak_ptr.h"
#include "boxes/peer_list_box.h"
#include "core/file_utilities.h"
#include "data/data_channel.h"
#include "data/data_chat.h"
#include "data/data_chat_participant_status.h"
#include "data/data_peer.h"
#include "data/data_session.h"
#include "data/data_thread.h"
#include "data/data_user.h"
#include "main/main_session.h"
#include "main/session/session_show.h"
#include "mtproto/mtproto_response.h"
#include "mtproto/sender.h"
#include "ui/boxes/confirm_box.h"
#include "ui/effects/round_checkbox.h"
#include "ui/widgets/buttons.h"
#include "ui/widgets/popup_menu.h"
#include "ui/painter.h"
#include "window/window_peer_menu.h"
#include "window/window_session_controller.h"

#include "styles/style_boxes.h"
#include "styles/style_layers.h"
#include "styles/style_menu_icons.h"
#include "styles/style_widgets.h"

#include <QtCore/QDateTime>
#include <QtCore/QFile>
#include <QtGui/QCursor>

namespace MilliyGram {
namespace {

constexpr auto kPageSize = 200;
constexpr auto kMaxMembers = 10000;
constexpr auto kStepDelay = crl::time(350);

// Known texts are translated, see mg_text.cpp.
[[nodiscard]] QString U(const char *text) {
	return Mg::Tr(text);
}

[[nodiscard]] QString FormatDate(TimeId date) {
	if (!date) {
		return QString();
	}
	return base::unixtime::parse(date).toString(u"dd.MM.yyyy HH:mm"_q);
}

[[nodiscard]] int FloodSeconds(const QString &type) {
	const auto index = type.lastIndexOf('_');
	const auto seconds = (index >= 0) ? type.mid(index + 1).toInt() : 0;
	return std::clamp(seconds, 1, 3600);
}

[[nodiscard]] QString CsvField(QString value) {
	if (value.contains(';')
		|| value.contains('"')
		|| value.contains('\n')
		|| value.contains('\r')) {
		value.replace(u"\""_q, u"\"\""_q);
		return '"' + value + '"';
	}
	return value;
}

class MemberRow final : public PeerListRow {
public:
	MemberRow(
		not_null<UserData*> user,
		Fn<void(not_null<PeerListRow*>)> repaint);

	void setSelected(bool selected, anim::type animated);

	void paintUserpicOverlay(
		QPainter &p,
		const style::PeerListItem &st,
		int x,
		int y,
		int outerWidth) override;

private:
	Ui::RoundCheckbox _check;

};

MemberRow::MemberRow(
	not_null<UserData*> user,
	Fn<void(not_null<PeerListRow*>)> repaint)
: PeerListRow(user)
, _check(st::defaultPeerListCheck, [=] { repaint(this); }) {
	_check.setDisplayInactive(true);
}

void MemberRow::setSelected(bool selected, anim::type animated) {
	_check.setChecked(selected, animated);
}

void MemberRow::paintUserpicOverlay(
		QPainter &p,
		const style::PeerListItem &st,
		int x,
		int y,
		int outerWidth) {
	const auto shift = st.photoSize
		+ st.checkbox.selectWidth
		- st::defaultPeerListCheck.size;
	_check.paint(p, x + shift, y + shift, outerWidth);
}

struct Member {
	not_null<UserData*> user;
	TimeId since = 0;
};

enum class JobKind {
	Kick,
	Restrict,
};

struct Job {
	JobKind kind = JobKind::Kick;
	TimeId until = 0;
	std::vector<not_null<UserData*>> users;
	int index = 0;
	int done = 0;
	int failed = 0;
	bool stopped = false;
};

class Controller final
	: public PeerListController
	, public base::has_weak_ptr {
public:
	Controller(
		not_null<Window::SessionController*> window,
		not_null<ChannelData*> channel);

	Main::Session &session() const override;
	void prepare() override;
	void rowClicked(not_null<PeerListRow*> row) override;
	base::unique_qptr<Ui::PopupMenu> rowContextMenu(
		QWidget *parent,
		not_null<PeerListRow*> row) override;
	bool rowDragSelectStart(not_null<PeerListRow*> row) override;
	void rowDragSelectUpdate(
		const std::vector<not_null<PeerListRow*>> &rows) override;
	void rowDragSelectFinish() override;
	bool trackSelectedList() override {
		return false;
	}

	[[nodiscard]] rpl::producer<int> selectedCountValue() const;
	[[nodiscard]] rpl::producer<bool> busyValue() const;
	void setParentWidget(QPointer<QWidget> widget);

	void fillMainMenu(not_null<Ui::PopupMenu*> menu);
	void fillActionsMenu(not_null<Ui::PopupMenu*> menu);
	void clearSelection();
	void kickSelected();
	void stopJob();

private:
	struct Press {
		PeerListRowId id = 0;
		bool select = false;
		bool dragged = false;
		bool held = true;
		base::flat_set<PeerListRowId> initial;
	};

	void load();
	void requestPage();
	void appendMembers(const std::vector<Api::ChatParticipant> &list);
	void refreshTitle();
	void toast(const QString &text);

	void toggleSelected(not_null<PeerListRow*> row);
	void applySelected(base::flat_set<PeerListRowId> ids);
	void selectWhere(
		Fn<bool(const Member&)> predicate,
		const QString &what);
	void selectAll();
	[[nodiscard]] std::vector<not_null<UserData*>> selectedUsers() const;

	void restrictSelected(TimeId duration, const QString &label);
	void addSelectedTo();
	void exportCsv();
	void startJob(Job job);
	void runJob();
	void finishJob();

	const not_null<Window::SessionController*> _window;
	const not_null<ChannelData*> _channel;
	MTP::Sender _api;
	QPointer<QWidget> _parent;

	std::vector<Member> _members;
	base::flat_map<PeerListRowId, TimeId> _since;
	int _offset = 0;
	int _total = 0;
	bool _loading = false;
	bool _loaded = false;
	mtpRequestId _requestId = 0;

	base::flat_set<PeerListRowId> _selected;
	std::optional<Press> _press;
	rpl::variable<int> _selectedCount = 0;
	rpl::variable<QString> _title;

	std::optional<Job> _job;
	rpl::variable<bool> _busy = false;

};

Controller::Controller(
	not_null<Window::SessionController*> window,
	not_null<ChannelData*> channel)
: _window(window)
, _channel(channel)
, _api(&channel->session().mtp()) {
}

Main::Session &Controller::session() const {
	return _channel->session();
}

rpl::producer<int> Controller::selectedCountValue() const {
	return _selectedCount.value();
}

rpl::producer<bool> Controller::busyValue() const {
	return _busy.value();
}

void Controller::setParentWidget(QPointer<QWidget> widget) {
	_parent = widget;
}

void Controller::prepare() {
	delegate()->peerListSetSearchMode(PeerListSearchMode::Enabled);
	delegate()->peerListSetTitle(_title.value());
	load();
}

void Controller::toast(const QString &text) {
	delegate()->peerListUiShow()->showToast(text);
}

void Controller::refreshTitle() {
	auto result = U("A'zolar");
	if (_job) {
		const auto &job = *_job;
		const auto verb = (job.kind == JobKind::Kick)
			? U("Chiqarilmoqda")
			: U("Cheklanmoqda");
		result = verb
			+ u": %1 / %2"_q.arg(job.index).arg(int(job.users.size()));
	} else if (_loading) {
		result = U("Yuklanmoqda: ")
			+ QString::number(_members.size())
			+ (_total > 0 ? (u" / "_q + QString::number(_total)) : QString());
	} else {
		result += u" ("_q + QString::number(_members.size()) + u")"_q;
		if (!_selected.empty()) {
			result += U(" · belgilangan: ")
				+ QString::number(_selected.size());
		}
	}
	_title = result;
}

void Controller::load() {
	if (_loading) {
		return;
	}
	_api.request(base::take(_requestId)).cancel();
	_loading = true;
	_loaded = false;
	_offset = 0;
	_total = 0;
	refreshTitle();
	requestPage();
}

void Controller::requestPage() {
	_requestId = _api.request(MTPchannels_GetParticipants(
		_channel->inputChannel(),
		MTP_channelParticipantsRecent(),
		MTP_int(_offset),
		MTP_int(kPageSize),
		MTP_long(0)
	)).done([=](const MTPchannels_ChannelParticipants &result) {
		_requestId = 0;
		auto received = 0;
		result.match([&](const MTPDchannels_channelParticipants &data) {
			const auto parsed = Api::ChatParticipants::Parse(
				_channel,
				data);
			_total = parsed.availableCount;
			received = int(parsed.list.size());
			appendMembers(parsed.list);
		}, [](const MTPDchannels_channelParticipantsNotModified &) {
		});
		_offset += received;
		const auto finished = !received
			|| (_offset >= _total)
			|| (_offset >= kMaxMembers);
		if (finished) {
			_loading = false;
			_loaded = true;
			refreshTitle();
			return;
		}
		refreshTitle();
		base::call_delayed(kStepDelay, this, [=] {
			requestPage();
		});
	}).fail([=](const MTP::Error &error) {
		_requestId = 0;
		if (MTP::IsFloodError(error)) {
			const auto seconds = FloodSeconds(error.type());
			base::call_delayed(seconds * crl::time(1000), this, [=] {
				requestPage();
			});
			return;
		}
		_loading = false;
		refreshTitle();
		toast(U("Ro'yxatni olib bo'lmadi: ") + error.type());
	}).handleFloodErrors().send();
}

void Controller::appendMembers(
		const std::vector<Api::ChatParticipant> &list) {
	const auto self = session().userId();
	for (const auto &participant : list) {
		if (!participant.isUser()
			|| participant.isCreatorOrAdmin()
			|| participant.isKicked()
			|| participant.userId() == self) {
			continue;
		}
		const auto user = _channel->owner().user(participant.userId());
		const auto id = PeerListRowId(user->id.value);
		if (_since.contains(id)) {
			continue;
		}
		const auto since = participant.memberSince();
		_since.emplace(id, since);
		_members.push_back({ .user = user, .since = since });

		auto row = std::make_unique<MemberRow>(
			user,
			[=](not_null<PeerListRow*> row) {
				delegate()->peerListUpdateRow(row);
			});
		auto status = U("qo'shilgan: ") + FormatDate(since);
		if (user->isInaccessible()) {
			status = U("o'chirilgan hisob · ") + status;
		} else if (user->isBot()) {
			status = U("bot · ") + status;
		}
		row->setCustomStatus(status);
		if (_selected.contains(id)) {
			row->setSelected(true, anim::type::instant);
		}
		delegate()->peerListAppendRow(std::move(row));
	}
	delegate()->peerListRefreshRows();
}

void Controller::rowClicked(not_null<PeerListRow*> row) {
	const auto press = base::take(_press);
	if (press && press->id == row->id() && press->dragged) {
		return;
	}
	toggleSelected(row);
}

base::unique_qptr<Ui::PopupMenu> Controller::rowContextMenu(
		QWidget *parent,
		not_null<PeerListRow*> row) {
	const auto peer = row->peer();
	const auto id = row->id();
	auto result = base::make_unique_q<Ui::PopupMenu>(
		parent,
		st::popupMenuWithIcons);
	result->addAction(
		U("Profilni ochish"),
		crl::guard(this, [=] { _window->showPeerInfo(peer); }),
		&st::menuIconProfile);
	result->addAction(
		_selected.contains(id) ? U("Belgilashni olib tashlash") : U("Belgilash"),
		crl::guard(this, [=] {
			if (const auto found = delegate()->peerListFindRow(id)) {
				toggleSelected(found);
			}
		}),
		&st::menuIconSelect);
	return result;
}

bool Controller::rowDragSelectStart(not_null<PeerListRow*> row) {
	_press = Press{
		.id = row->id(),
		.select = !_selected.contains(row->id()),
		.initial = _selected,
	};
	return true;
}

void Controller::rowDragSelectUpdate(
		const std::vector<not_null<PeerListRow*>> &rows) {
	if (!_press || !_press->held) {
		return;
	} else if (!_press->dragged && rows.size() < 2) {
		return;
	}
	_press->dragged = true;
	auto ids = _press->initial;
	for (const auto &row : rows) {
		if (_press->select) {
			ids.emplace(row->id());
		} else {
			ids.remove(row->id());
		}
	}
	applySelected(std::move(ids));
}

void Controller::rowDragSelectFinish() {
	if (_press) {
		_press->held = false;
	}
}

void Controller::toggleSelected(not_null<PeerListRow*> row) {
	auto ids = _selected;
	if (!ids.remove(row->id())) {
		ids.emplace(row->id());
	}
	applySelected(std::move(ids));
}

void Controller::applySelected(base::flat_set<PeerListRowId> ids) {
	const auto animated = (ids.size() > 200)
		? anim::type::instant
		: anim::type::normal;
	const auto set = [&](PeerListRowId id, bool selected) {
		if (const auto row = delegate()->peerListFindRow(id)) {
			static_cast<MemberRow*>(row)->setSelected(selected, animated);
			delegate()->peerListUpdateRow(row);
		}
	};
	for (const auto id : _selected) {
		if (!ids.contains(id)) {
			set(id, false);
		}
	}
	for (const auto id : ids) {
		if (!_selected.contains(id)) {
			set(id, true);
		}
	}
	_selected = std::move(ids);
	_selectedCount = int(_selected.size());
	refreshTitle();
}

void Controller::clearSelection() {
	_press = std::nullopt;
	applySelected({});
}

void Controller::selectAll() {
	auto ids = _selected;
	for (const auto &member : _members) {
		ids.emplace(PeerListRowId(member.user->id.value));
	}
	applySelected(std::move(ids));
}

void Controller::selectWhere(
		Fn<bool(const Member&)> predicate,
		const QString &what) {
	auto ids = _selected;
	auto added = 0;
	for (const auto &member : _members) {
		const auto id = PeerListRowId(member.user->id.value);
		if (predicate(member) && !ids.contains(id)) {
			ids.emplace(id);
			++added;
		}
	}
	applySelected(std::move(ids));
	toast(added
		? (what + U(": ") + QString::number(added) + U(" ta belgilandi"))
		: (what + U(": yuklangan ro'yxatda topilmadi")));
}

std::vector<not_null<UserData*>> Controller::selectedUsers() const {
	auto result = std::vector<not_null<UserData*>>();
	result.reserve(_selected.size());
	for (const auto &member : _members) {
		if (_selected.contains(PeerListRowId(member.user->id.value))) {
			result.push_back(member.user);
		}
	}
	return result;
}

void Controller::fillMainMenu(not_null<Ui::PopupMenu*> menu) {
	const auto now = base::unixtime::now();
	const auto joinedWithin = [=](TimeId seconds) {
		return [=](const Member &member) {
			return member.since > 0 && (now - member.since) <= seconds;
		};
	};
	menu->addAction(
		U("Hammasini belgilash"),
		crl::guard(this, [=] { selectAll(); }),
		&st::menuIconSelect);
	menu->addAction(
		U("Belgilashni bekor qilish"),
		crl::guard(this, [=] { clearSelection(); }),
		&st::menuIconCancel);
	menu->addSeparator();
	menu->addAction(
		U("O'chirilgan hisoblar"),
		crl::guard(this, [=] {
			selectWhere([](const Member &member) {
				return member.user->isInaccessible();
			}, U("O'chirilgan hisoblar"));
		}),
		&st::menuIconDelete);
	menu->addAction(
		U("Botlar"),
		crl::guard(this, [=] {
			selectWhere([](const Member &member) {
				return member.user->isBot();
			}, U("Botlar"));
		}),
		&st::menuIconAdmin);
	menu->addAction(
		U("Rasmsiz va username'siz"),
		crl::guard(this, [=] {
			selectWhere([](const Member &member) {
				return !member.user->hasUserpic()
					&& member.user->username().isEmpty()
					&& !member.user->isInaccessible();
			}, U("Rasmsiz va username'siz"));
		}),
		&st::menuIconProfile);
	menu->addAction(
		U("Oxirgi 1 soatda qo'shilganlar"),
		crl::guard(this, [=] {
			selectWhere(joinedWithin(3600), U("Oxirgi 1 soat"));
		}),
		&st::menuIconInvite);
	menu->addAction(
		U("Oxirgi 24 soatda qo'shilganlar"),
		crl::guard(this, [=] {
			selectWhere(joinedWithin(86400), U("Oxirgi 24 soat"));
		}),
		&st::menuIconInvite);
	menu->addAction(
		U("Oxirgi 7 kunda qo'shilganlar"),
		crl::guard(this, [=] {
			selectWhere(joinedWithin(7 * 86400), U("Oxirgi 7 kun"));
		}),
		&st::menuIconInvite);
	menu->addSeparator();
	menu->addAction(
		U("Ro'yxatni eksport qilish (CSV)"),
		crl::guard(this, [=] { exportCsv(); }),
		&st::menuIconExport);
	menu->addAction(
		U("Qayta yuklash"),
		crl::guard(this, [=] {
			if (_job) {
				return;
			}
			clearSelection();
			for (const auto &member : base::take(_members)) {
				const auto id = PeerListRowId(member.user->id.value);
				if (const auto row = delegate()->peerListFindRow(id)) {
					delegate()->peerListRemoveRow(row);
				}
			}
			_since.clear();
			delegate()->peerListRefreshRows();
			load();
		}),
		&st::menuIconRestore);
}

void Controller::fillActionsMenu(not_null<Ui::PopupMenu*> menu) {
	menu->addAction(
		U("Boshqa guruh yoki kanalga qo'shish"),
		crl::guard(this, [=] { addSelectedTo(); }),
		&st::menuIconInvite);
	if (_channel->isMegagroup()) {
		menu->addSeparator();
		menu->addAction(
			U("Yozishni cheklash: 1 soat"),
			crl::guard(this, [=] { restrictSelected(3600, U("1 soat")); }),
			&st::menuIconMute);
		menu->addAction(
			U("Yozishni cheklash: 1 kun"),
			crl::guard(this, [=] { restrictSelected(86400, U("1 kun")); }),
			&st::menuIconMute);
		menu->addAction(
			U("Yozishni cheklash: 1 hafta"),
			crl::guard(this, [=] {
				restrictSelected(7 * 86400, U("1 hafta"));
			}),
			&st::menuIconMute);
		menu->addAction(
			U("Yozishni cheklash: doimiy"),
			crl::guard(this, [=] { restrictSelected(0, U("doimiy")); }),
			&st::menuIconBlock);
	}
	menu->addSeparator();
	menu->addAction(
		U("Belgilanganlarni eksport qilish (CSV)"),
		crl::guard(this, [=] { exportCsv(); }),
		&st::menuIconExport);
}

void Controller::kickSelected() {
	auto users = selectedUsers();
	if (users.empty() || _job) {
		return;
	}
	const auto count = int(users.size());
	const auto text = QString::number(count)
		+ U(" ta a'zo chiqarib yuborilsinmi?\n\n")
		+ U("Chiqarilganlar \"Chetlatilganlar\" ro'yxatiga tushadi va havola orqali qayta kira olmaydi. Istasangiz, u yerdan blokdan chiqarishingiz mumkin.")
		+ ((count > 50)
			? (U("\n\nTelegram cheklovlari sababli jarayon bir necha daqiqa davom etishi mumkin. Uni istalgan payt to'xtatish mumkin."))
			: QString());
	delegate()->peerListUiShow()->showBox(Ui::MakeConfirmBox({
		.text = text,
		.confirmed = crl::guard(this, [=](Fn<void()> close) {
			close();
			auto job = Job();
			job.kind = JobKind::Kick;
			job.users = users;
			startJob(std::move(job));
		}),
		.confirmText = U("Chiqarish"),
		.confirmStyle = &st::attentionBoxButton,
	}));
}

void Controller::restrictSelected(TimeId duration, const QString &label) {
	auto users = selectedUsers();
	if (users.empty() || _job) {
		if (users.empty()) {
			toast(U("Avval a'zolarni belgilang"));
		}
		return;
	}
	const auto text = QString::number(users.size())
		+ U(" ta a'zoga yozish taqiqlansinmi? Muddat: ")
		+ label
		+ U(".\n\nUlar guruhni o'qiy oladi, lekin xabar, media va stiker yubora olmaydi.");
	delegate()->peerListUiShow()->showBox(Ui::MakeConfirmBox({
		.text = text,
		.confirmed = crl::guard(this, [=](Fn<void()> close) {
			close();
			auto job = Job();
			job.kind = JobKind::Restrict;
			job.until = duration ? (base::unixtime::now() + duration) : 0;
			job.users = users;
			startJob(std::move(job));
		}),
		.confirmText = U("Cheklash"),
		.confirmStyle = &st::attentionBoxButton,
	}));
}

void Controller::startJob(Job job) {
	_job = std::move(job);
	_busy = true;
	refreshTitle();
	runJob();
}

void Controller::stopJob() {
	if (_job) {
		_job->stopped = true;
	}
}

void Controller::runJob() {
	if (!_job) {
		return;
	}
	auto &job = *_job;
	if (job.stopped || job.index >= int(job.users.size())) {
		finishJob();
		return;
	}
	refreshTitle();
	const auto user = job.users[job.index];
	const auto kick = (job.kind == JobKind::Kick);
	const auto rights = kick
		? ChannelData::KickedRestrictedRights(user)
		: ChatRestrictionsInfo(Data::AllSendRestrictions(), job.until);
	const auto channel = _channel;
	_api.request(MTPchannels_EditBanned(
		channel->inputChannel(),
		user->input(),
		RestrictionsToMTP(rights)
	)).done(crl::guard(this, [=](const MTPUpdates &result) {
		channel->session().api().applyUpdates(result);
		channel->applyEditBanned(user, ChatRestrictionsInfo(), rights);
		if (!_job) {
			return;
		}
		++_job->done;
		++_job->index;
		const auto id = PeerListRowId(user->id.value);
		if (const auto row = delegate()->peerListFindRow(id)) {
			if (kick) {
				auto ids = _selected;
				ids.remove(id);
				applySelected(std::move(ids));
				_members.erase(
					ranges::remove(_members, user, &Member::user),
					end(_members));
				_since.remove(id);
				delegate()->peerListRemoveRow(row);
				delegate()->peerListRefreshRows();
			} else {
				row->setCustomStatus(U("yozishi cheklangan"));
				delegate()->peerListUpdateRow(row);
			}
		}
		base::call_delayed(kStepDelay, this, [=] { runJob(); });
	})).fail(crl::guard(this, [=](const MTP::Error &error) {
		if (!_job) {
			return;
		}
		if (MTP::IsFloodError(error)) {
			const auto seconds = FloodSeconds(error.type());
			_title = U("Telegram cheklovi: ")
				+ QString::number(seconds)
				+ U(" soniya kutilmoqda…");
			base::call_delayed(
				seconds * crl::time(1000) + 500,
				this,
				[=] { runJob(); });
			return;
		}
		++_job->failed;
		++_job->index;
		base::call_delayed(kStepDelay, this, [=] { runJob(); });
	})).handleFloodErrors().send();
}

void Controller::finishJob() {
	if (!_job) {
		return;
	}
	const auto job = base::take(_job);
	_busy = false;
	refreshTitle();
	const auto verb = (job->kind == JobKind::Kick)
		? U("Chiqarildi: ")
		: U("Cheklandi: ");
	auto text = verb + QString::number(job->done);
	if (job->failed) {
		text += U(", bo'lmadi: ") + QString::number(job->failed);
	}
	if (job->stopped) {
		text += U(" (to'xtatildi)");
	}
	toast(text);
}

void Controller::addSelectedTo() {
	const auto users = selectedUsers();
	if (users.empty()) {
		toast(U("Avval a'zolarni belgilang"));
		return;
	}
	const auto weak = base::make_weak(this);
	const auto show = delegate()->peerListUiShow();
	const auto channel = _channel;
	Window::ShowChooseRecipientBox(
		_window,
		[=](not_null<Data::Thread*> thread) {
			const auto peer = thread->peer();
			const auto canAdd = peer->isChat()
				? peer->asChat()->canAddMembers()
				: peer->isChannel()
				? peer->asChannel()->canAddMembers()
				: false;
			if (!canAdd) {
				show->showToast(U("Bu chatga a'zo qo'shish huquqingiz yo'q"));
				return false;
			}
			if (peer == channel) {
				show->showToast(U("Ular allaqachon shu chatda"));
				return false;
			}
			peer->session().api().chatParticipants().add(
				show,
				peer,
				users,
				true);
			show->showToast(QString::number(users.size())
				+ U(" ta a'zo \"")
				+ peer->name()
				+ U("\" ga qo'shilmoqda"));
			if (const auto strong = weak.get()) {
				strong->clearSelection();
			}
			return true;
		},
		rpl::single(U("Qaysi chatga qo'shilsin?")));
}

void Controller::exportCsv() {
	const auto selectedOnly = !_selected.empty();
	auto lines = QStringList();
	lines.push_back(U("№;ID;Ism;Familiya;Username;Telefon;Qo'shilgan;Bot;O'chirilgan hisob"));
	auto index = 0;
	for (const auto &member : _members) {
		const auto user = member.user;
		if (selectedOnly
			&& !_selected.contains(PeerListRowId(user->id.value))) {
			continue;
		}
		const auto username = user->username();
		lines.push_back(QStringList{
			QString::number(++index),
			QString::number(peerToUser(user->id).bare),
			CsvField(user->firstName),
			CsvField(user->lastName),
			username.isEmpty() ? QString() : (u"@"_q + username),
			CsvField(user->phone()),
			FormatDate(member.since),
			user->isBot() ? U("ha") : QString(),
			user->isInaccessible() ? U("ha") : QString(),
		}.join(';'));
	}
	if (!index) {
		toast(U("Eksport qilinadigan a'zo yo'q"));
		return;
	}
	const auto content = lines.join(u"\r\n"_q) + u"\r\n"_q;
	const auto count = index;
	const auto weak = base::make_weak(this);
	FileDialog::GetWritePath(
		_parent,
		U("Ro'yxatni saqlash"),
		u"CSV (*.csv);;"_q + FileDialog::AllFilesFilter(),
		filedialogDefaultName(u"members"_q, u".csv"_q),
		[=](QString &&path) {
			if (path.isEmpty()) {
				return;
			}
			QFile file(path);
			if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
				if (const auto strong = weak.get()) {
					strong->toast(U("Faylni yozib bo'lmadi"));
				}
				return;
			}
			file.write("\xEF\xBB\xBF");
			file.write(content.toUtf8());
			file.close();
			if (const auto strong = weak.get()) {
				strong->toast(QString::number(count)
					+ U(" ta a'zo saqlandi"));
			}
		});
}

} // namespace

bool CanManageMembers(not_null<PeerData*> peer) {
	const auto channel = peer->asChannel();
	return channel
		&& channel->canBanMembers()
		&& (channel->isMegagroup() || channel->canViewMembers());
}

void ShowMembersManager(
		not_null<Window::SessionController*> window,
		not_null<ChannelData*> channel) {
	auto controller = std::make_unique<Controller>(window, channel);
	const auto raw = controller.get();
	auto init = [=](not_null<PeerListBox*> box) {
		struct State {
			base::unique_qptr<Ui::PopupMenu> menu;
		};
		const auto state = box->lifetime().make_state<State>();
		raw->setParentWidget(box.get());
		const auto showMenu = [=](bool actions) {
			state->menu = base::make_unique_q<Ui::PopupMenu>(
				box.get(),
				st::popupMenuWithIcons);
			if (actions) {
				raw->fillActionsMenu(state->menu.get());
			} else {
				raw->fillMainMenu(state->menu.get());
			}
			state->menu->popup(QCursor::pos());
		};
		rpl::combine(
			raw->selectedCountValue() | rpl::map(rpl::mappers::_1 > 0),
			raw->busyValue()
		) | rpl::distinct_until_changed(
		) | rpl::on_next([=](bool selecting, bool busy) {
			box->clearButtons();
			if (busy) {
				box->addButton(
					rpl::single(U("To'xtatish")),
					[=] { raw->stopJob(); });
			} else if (selecting) {
				box->addButton(
					rpl::single(U("Chiqarish")),
					[=] { raw->kickSelected(); },
					st::attentionBoxButton);
				box->addButton(
					rpl::single(U("Amallar")),
					[=] { showMenu(true); });
				box->addLeftButton(
					rpl::single(U("Bekor qilish")),
					[=] { raw->clearSelection(); });
			} else {
				box->addButton(
					rpl::single(U("Yopish")),
					[=] { box->closeBox(); });
				box->addLeftButton(
					rpl::single(U("Tez belgilash")),
					[=] { showMenu(false); });
			}
			box->addTopButton(st::boxTitleMenu, [=] { showMenu(false); });
		}, box->lifetime());
	};
	window->show(Box<PeerListBox>(std::move(controller), std::move(init)));
}

} // namespace MilliyGram
