/*
This file is part of MilliyGram Desktop,
an unofficial Telegram client based on Telegram Desktop.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#include "milliygram/hidden_accounts.h"

#include "base/openssl_help.h"
#include "core/application.h"
#include "main/main_account.h"
#include "main/main_domain.h"
#include "main/main_session.h"
#include "mtproto/mtproto_config.h"
#include "settings.h"
#include "window/notifications_manager.h"
#include "window/window_controller.h"
#include "window/window_session_controller.h"

#include <QtCore/QDir>
#include <QtCore/QFile>
#include <QtCore/QFileInfo>
#include <QtCore/QJsonArray>
#include <QtCore/QJsonDocument>
#include <QtCore/QJsonObject>

namespace Mg {
namespace {

constexpr auto kIterations = 100'000;
constexpr auto kSaltSize = 32;

struct State {
	base::flat_set<uint64> ids;
	QByteArray hash;
	QByteArray salt;
	uint64 lastVisible = 0;
	bool hideOnLeave = true;
	bool keptUnlocked = false;
	bool unlocked = false;
	bool loaded = false;
	int fileDialogs = 0;
	rpl::event_stream<> changes;
};

[[nodiscard]] QString FilePath() {
	return cWorkingDir() + u"tdata/milliygram_hidden_accounts.json"_q;
}

void Load(State &state) {
	auto file = QFile(FilePath());
	if (!file.open(QIODevice::ReadOnly)) {
		return;
	}
	const auto document = QJsonDocument::fromJson(file.readAll());
	if (!document.isObject()) {
		return;
	}
	const auto root = document.object();
	for (const auto &value : root.value(u"ids"_q).toArray()) {
		if (const auto id = value.toString().toULongLong()) {
			state.ids.emplace(id);
		}
	}
	state.hash = QByteArray::fromBase64(
		root.value(u"hash"_q).toString().toLatin1());
	state.salt = QByteArray::fromBase64(
		root.value(u"salt"_q).toString().toLatin1());
	if (state.hash.isEmpty() || state.salt.isEmpty()) {
		state.hash = state.salt = QByteArray();
		state.ids.clear();
	}
	state.lastVisible = root.value(u"last_visible"_q).toString().toULongLong();
	state.hideOnLeave = root.value(u"hide_on_leave"_q).toBool(true);
	state.keptUnlocked = root.value(u"kept_unlocked"_q).toBool(false);
}

[[nodiscard]] State &Current() {
	static auto result = State();
	if (!result.loaded) {
		result.loaded = true;
		Load(result);
		result.unlocked = !result.hideOnLeave && result.keptUnlocked;
	}
	return result;
}

void Save() {
	const auto &state = Current();
	const auto path = FilePath();
	if (state.hash.isEmpty() && state.ids.empty()) {
		QFile::remove(path);
		return;
	}
	auto ids = QJsonArray();
	for (const auto id : state.ids) {
		ids.push_back(QString::number(id));
	}
	auto root = QJsonObject();
	root.insert(u"ids"_q, ids);
	root.insert(u"hash"_q, QString::fromLatin1(state.hash.toBase64()));
	root.insert(u"salt"_q, QString::fromLatin1(state.salt.toBase64()));
	root.insert(u"last_visible"_q, QString::number(state.lastVisible));
	root.insert(u"hide_on_leave"_q, state.hideOnLeave);
	root.insert(u"kept_unlocked"_q, state.keptUnlocked);

	QDir().mkpath(QFileInfo(path).absolutePath());
	auto file = QFile(path);
	if (file.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
		file.write(QJsonDocument(root).toJson(QJsonDocument::Compact));
	}
}

[[nodiscard]] QByteArray Derive(const QString &code, const QByteArray &salt) {
	const auto utf = code.toUtf8();
	const auto result = openssl::Pbkdf2Sha512(
		bytes::make_span(utf),
		bytes::make_span(salt),
		kIterations);
	return QByteArray(
		reinterpret_cast<const char*>(result.data()),
		int(result.size()));
}

[[nodiscard]] uint64 IdOf(not_null<Main::Account*> account) {
	return account->sessionExists() ? account->session().uniqueId() : 0;
}

void Changed() {
	Current().changes.fire({});
	if (Core::IsAppLaunched() && Core::App().domain().started()) {
		Core::App().domain().notifyUnreadBadgeChanged();
	}
}

[[nodiscard]] Main::Account *VisibleAccount() {
	const auto &state = Current();
	auto result = (Main::Account*)nullptr;
	for (const auto &account : Core::App().domain().orderedAccounts()) {
		if (!account->sessionExists() || IsHiddenAccount(account)) {
			continue;
		} else if (IdOf(account) == state.lastVisible) {
			return account;
		} else if (!result) {
			result = account;
		}
	}
	return result;
}

void LeaveConcealed() {
	auto &domain = Core::App().domain();
	if (!domain.started()) {
		return;
	}
	if (IsConcealedAccount(&domain.active())) {
		if (const auto visible = VisibleAccount()) {
			domain.activate(visible);
		} else {
			domain.addActivated(MTP::Environment::Production);
		}
	}
	auto windows = std::vector<not_null<Window::Controller*>>();
	for (const auto &[index, account] : domain.accounts()) {
		if (!IsConcealedAccount(account.get())) {
			continue;
		}
		for (const auto &controller : account->session().windows()) {
			const auto window = not_null(&controller->window());
			if (!ranges::contains(windows, window)) {
				windows.push_back(window);
			}
		}
	}
	for (const auto window : windows) {
		if (window->isPrimary()) {
			window->close();
		} else {
			Core::App().closeWindow(window);
		}
	}
}

void LockOnLeave() {
	if (Current().hideOnLeave) {
		LockHiddenAccounts();
	}
}

} // namespace

bool IsHiddenAccount(not_null<Main::Account*> account) {
	const auto &state = Current();
	if (state.ids.empty()) {
		return false;
	}
	const auto id = IdOf(account);
	return id && state.ids.contains(id);
}

bool IsConcealedAccount(not_null<Main::Account*> account) {
	return !Current().unlocked && IsHiddenAccount(account);
}

bool IsListedAccount(
		not_null<Main::Account*> account,
		Main::Account *current) {
	return account->sessionExists()
		&& (account.get() == current || !IsHiddenAccount(account));
}

int ListedAccountsCount(Main::Account *current) {
	auto result = 0;
	for (const auto &[index, account] : Core::App().domain().accounts()) {
		if (IsListedAccount(account.get(), current)) {
			++result;
		}
	}
	return result;
}

int ListedAccountsCount() {
	auto &domain = Core::App().domain();
	return ListedAccountsCount(domain.started() ? &domain.active() : nullptr);
}

std::vector<not_null<Main::Account*>> ListedOrderedAccounts(
		Main::Account *current) {
	auto result = Core::App().domain().orderedAccounts();
	result.erase(ranges::remove_if(result, [&](not_null<Main::Account*> a) {
		return (a.get() != current) && IsHiddenAccount(a);
	}), end(result));
	return result;
}

std::vector<not_null<Main::Account*>> HiddenOrderedAccounts() {
	auto result = Core::App().domain().orderedAccounts();
	result.erase(ranges::remove_if(result, [](not_null<Main::Account*> a) {
		return !IsHiddenAccount(a);
	}), end(result));
	return result;
}

rpl::producer<> HiddenAccountsChanges() {
	return Current().changes.events();
}

bool HasHiddenAccountsCode() {
	return !Current().hash.isEmpty();
}

bool CheckHiddenAccountsCode(const QString &code) {
	const auto &state = Current();
	if (state.hash.isEmpty() || code.isEmpty()) {
		return false;
	}
	const auto derived = Derive(code, state.salt);
	return (derived.size() == state.hash.size())
		&& !bytes::compare(
			bytes::make_span(derived),
			bytes::make_span(state.hash));
}

void SetHiddenAccountsCode(const QString &code) {
	auto &state = Current();
	auto salt = bytes::vector(kSaltSize);
	bytes::set_random(salt);
	state.salt = QByteArray(
		reinterpret_cast<const char*>(salt.data()),
		int(salt.size()));
	state.hash = Derive(code, state.salt);
	Save();
	UnlockHiddenAccounts();
	Changed();
}

bool HiddenAccountsUnlocked() {
	return Current().unlocked;
}

void UnlockHiddenAccounts() {
	auto &state = Current();
	if (!state.hideOnLeave && !state.keptUnlocked) {
		state.keptUnlocked = true;
		Save();
	}
	if (state.unlocked) {
		return;
	}
	state.unlocked = true;
	Changed();
}

void LockHiddenAccounts() {
	auto &state = Current();
	if (state.keptUnlocked) {
		state.keptUnlocked = false;
		Save();
	}
	if (!state.unlocked) {
		return;
	}
	state.unlocked = false;
	Changed();
	LeaveConcealed();
}

bool HideHiddenAccountsOnLeave() {
	return Current().hideOnLeave;
}

void SetHideHiddenAccountsOnLeave(bool hide) {
	auto &state = Current();
	state.hideOnLeave = hide;
	state.keptUnlocked = !hide && state.unlocked;
	Save();
}

void TurnOffHiddenAccounts() {
	auto &state = Current();
	state.ids.clear();
	state.hash = state.salt = QByteArray();
	state.hideOnLeave = true;
	state.keptUnlocked = false;
	state.unlocked = false;
	Save();
	Changed();
}

bool CanHideAccount(not_null<Main::Account*> account) {
	for (const auto &[index, other] : Core::App().domain().accounts()) {
		if (other.get() != account
			&& other->sessionExists()
			&& !IsHiddenAccount(other.get())) {
			return true;
		}
	}
	return false;
}

void SetAccountHidden(not_null<Main::Account*> account, bool hidden) {
	const auto id = IdOf(account);
	if (!id) {
		return;
	}
	auto &state = Current();
	if (hidden) {
		state.ids.emplace(id);
	} else {
		state.ids.remove(id);
	}
	Save();
	if (hidden) {
		Core::App().notifications().clearFromSession(&account->session());
	}
	Changed();
	if (hidden && !state.unlocked) {
		LeaveConcealed();
	}
}

Main::Account *VisibleAccountInstead(not_null<Main::Account*> account) {
	if (!IsConcealedAccount(account)) {
		return account;
	} else if (const auto visible = VisibleAccount()) {
		return visible;
	}
	for (const auto &[index, other] : Core::App().domain().accounts()) {
		if (!other->sessionExists()) {
			return other.get();
		}
	}
	return nullptr;
}

void ForgetHiddenAccount(uint64 sessionUniqueId) {
	auto &state = Current();
	if (state.ids.remove(sessionUniqueId)) {
		Save();
	}
}

void HiddenAccountsFileDialogShown(bool shown) {
	auto &state = Current();
	state.fileDialogs = std::max(state.fileDialogs + (shown ? 1 : -1), 0);
}

void SetupHiddenAccounts() {
	static auto lifetime = rpl::lifetime();
	const auto app = &Core::App();

	app->domain().activeValue(
	) | rpl::on_next([](Main::Account *account) {
		auto &state = Current();
		const auto id = account ? IdOf(account) : 0;
		if (id
			&& id != state.lastVisible
			&& !IsHiddenAccount(account)
			&& !state.hash.isEmpty()) {
			state.lastVisible = id;
			Save();
		}
	}, lifetime);

	app->appDeactivatedValue(
	) | rpl::filter([](bool deactivated) {
		return deactivated && !Current().fileDialogs;
	}) | rpl::on_next([] {
		crl::on_main(LockOnLeave);
	}, lifetime);

	rpl::merge(
		app->screenIsLockedValue() | rpl::filter(rpl::mappers::_1),
		app->passcodeLockChanges() | rpl::filter(rpl::mappers::_1),
		app->systemSleepEvents() | rpl::map_to(true)
	) | rpl::on_next([] {
		crl::on_main(LockOnLeave);
	}, lifetime);
}

} // namespace Mg
