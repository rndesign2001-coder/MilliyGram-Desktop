/*
This file is part of MilliyGram Desktop,
an unofficial Telegram client based on Telegram Desktop.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#include "milliygram/hidden_accounts_box.h"

#include "base/event_filter.h"
#include "base/timer.h"
#include "core/application.h"
#include "data/data_user.h"
#include "milliygram/hidden_accounts.h"
#include "lang/lang_keys.h"
#include "main/main_account.h"
#include "main/main_domain.h"
#include "main/main_session.h"
#include "ui/boxes/confirm_box.h"
#include "ui/controls/button_context_menu.h"
#include "ui/layers/generic_box.h"
#include "ui/painter.h"
#include "ui/vertical_list.h"
#include "ui/widgets/buttons.h"
#include "ui/widgets/fields/password_input.h"
#include "ui/widgets/labels.h"
#include "ui/widgets/menu/menu_add_action_callback_factory.h"
#include "ui/widgets/popup_menu.h"
#include "ui/wrap/vertical_layout.h"
#include "window/window_controller.h"
#include "window/window_session_controller.h"
#include "styles/style_layers.h"
#include "styles/style_menu_icons.h"
#include "styles/style_settings.h"
#include "styles/style_widgets.h"
#include "styles/style_window.h"

namespace Mg {
namespace {

constexpr auto kHoldDuration = crl::time(500);

[[nodiscard]] not_null<Ui::PasswordInput*> AddCodeRow(
		not_null<Ui::GenericBox*> box,
		rpl::producer<QString> placeholder) {
	auto container = object_ptr<Ui::RpWidget>(box);
	const auto raw = container.data();
	const auto field = Ui::CreateChild<Ui::PasswordInput>(
		raw,
		st::defaultInputField,
		std::move(placeholder));
	raw->resize(raw->width(), field->height());
	raw->widthValue() | rpl::on_next([=](int width) {
		field->resize(width, field->height());
		field->moveToLeft(0, 0);
	}, raw->lifetime());
	field->heightValue() | rpl::on_next([=](int height) {
		raw->resize(raw->width(), height);
	}, raw->lifetime());
	box->addRow(std::move(container));
	return field;
}

void AddAbout(not_null<Ui::GenericBox*> box, rpl::producer<QString> text) {
	box->addRow(
		object_ptr<Ui::FlatLabel>(box, std::move(text), st::boxLabel),
		st::boxRowPadding + QMargins(0, 0, 0, st::boxLittleSkip));
}

void CloseAndRun(not_null<Ui::GenericBox*> box, Fn<void()> callback) {
	box->closeBox();
	if (callback) {
		crl::on_main(std::move(callback));
	}
}

void CodeBox(not_null<Ui::GenericBox*> box, Fn<void()> accepted) {
	box->setTitle(tr::lng_mg_hidden_accounts());
	const auto field = AddCodeRow(box, tr::lng_mg_hidden_enter_code());
	box->addRow(
		object_ptr<Ui::FlatLabel>(
			box,
			tr::lng_mg_hidden_forgot(),
			st::boxDividerLabel),
		st::boxRowPadding + QMargins(0, st::boxLittleSkip, 0, 0));
	box->setFocusCallback([=] { field->setFocusFast(); });

	const auto submit = [=] {
		if (!CheckHiddenAccountsCode(field->getLastText())) {
			field->showError();
			field->setText(QString());
			return;
		}
		UnlockHiddenAccounts();
		CloseAndRun(box, accepted);
	};
	QObject::connect(field, &Ui::MaskedInputField::submitted, field, submit);
	box->addButton(tr::lng_mg_chat_lock_open(), submit);
	box->addButton(tr::lng_cancel(), [=] { box->closeBox(); });
}

void CreateCodeBox(
		not_null<Ui::GenericBox*> box,
		bool changing,
		Fn<void()> saved) {
	box->setTitle(changing
		? tr::lng_mg_hidden_change_code()
		: tr::lng_mg_hidden_accounts());
	if (!changing) {
		AddAbout(box, tr::lng_mg_hidden_about_off());
	}
	AddAbout(box, tr::lng_mg_hidden_create_about());
	const auto enter = AddCodeRow(box, tr::lng_mg_hidden_enter_code());
	const auto repeat = AddCodeRow(box, tr::lng_mg_hidden_repeat_code());
	box->setFocusCallback([=] { enter->setFocusFast(); });

	const auto save = [=] {
		const auto code = enter->getLastText();
		if (code.isEmpty()) {
			enter->showError();
			return;
		} else if (code != repeat->getLastText()) {
			repeat->showError();
			repeat->setText(QString());
			return;
		}
		SetHiddenAccountsCode(code);
		CloseAndRun(box, saved);
	};
	QObject::connect(
		enter,
		&Ui::MaskedInputField::submitted,
		enter,
		[=] { repeat->setFocusFast(); });
	QObject::connect(repeat, &Ui::MaskedInputField::submitted, repeat, save);
	box->addButton(tr::lng_settings_save(), save);
	box->addButton(tr::lng_cancel(), [=] { box->closeBox(); });
}

void SettingsBox(
		not_null<Ui::GenericBox*> box,
		not_null<Window::SessionController*> controller) {
	box->setTitle(tr::lng_mg_hidden_accounts());
	box->setWidth(st::boxWideWidth);
	AddAbout(box, tr::lng_mg_hidden_about_on());

	const auto container = box->verticalLayout();
	Ui::AddSkip(container);
	const auto change = container->add(object_ptr<Ui::SettingsButton>(
		container,
		tr::lng_mg_hidden_change_code(),
		st::settingsButtonNoIcon));
	change->setClickedCallback([=] {
		controller->show(Box(CreateCodeBox, true, crl::guard(controller, [=] {
			controller->showToast(tr::lng_mg_hidden_code_changed(tr::now));
		})));
	});
	const auto hide = container->add(object_ptr<Ui::SettingsButton>(
		container,
		tr::lng_mg_hidden_hide_on_leave(),
		st::settingsButtonNoIcon));
	hide->toggleOn(rpl::single(HideHiddenAccountsOnLeave()));
	hide->toggledChanges() | rpl::on_next([](bool toggled) {
		SetHideHiddenAccountsOnLeave(toggled);
	}, hide->lifetime());
	Ui::AddSkip(container);
	Ui::AddDividerText(container, tr::lng_mg_hidden_hide_on_leave_about());
	Ui::AddSkip(container);
	const auto off = container->add(object_ptr<Ui::SettingsButton>(
		container,
		tr::lng_mg_hidden_turn_off(),
		st::settingsAttentionButton));
	off->setClickedCallback([=] {
		controller->show(Ui::MakeConfirmBox({
			.text = tr::lng_mg_hidden_turn_off_about(),
			.confirmed = [](Fn<void()> close) {
				TurnOffHiddenAccounts();
				close();
			},
			.confirmText = tr::lng_mg_hidden_turn_off_button(),
			.confirmStyle = &st::attentionBoxButton,
			.title = tr::lng_mg_hidden_turn_off(),
		}));
	});

	HiddenAccountsChanges() | rpl::filter([] {
		return !HasHiddenAccountsCode() || !HiddenAccountsUnlocked();
	}) | rpl::on_next([=] {
		box->closeBox();
	}, box->lifetime());
	box->addButton(tr::lng_close(), [=] { box->closeBox(); });
}

[[nodiscard]] object_ptr<Ui::SettingsButton> MakeAccountRow(
		not_null<QWidget*> parent,
		not_null<Ui::GenericBox*> box,
		not_null<Window::SessionController*> controller,
		not_null<Main::Account*> account) {
	const auto session = &account->session();
	const auto user = session->user();
	auto result = object_ptr<Ui::SettingsButton>(
		parent,
		rpl::single(user->name()),
		st::mainMenuAddAccountButton);
	const auto raw = result.data();

	struct State {
		explicit State(QWidget *parent) : userpic(parent) {
			userpic.setAttribute(Qt::WA_TransparentForMouseEvents);
		}

		Ui::RpWidget userpic;
		Ui::PeerUserpicView view;
	};
	const auto state = raw->lifetime().make_state<State>(raw);
	const auto size = st::mainMenuAccountSize;
	raw->heightValue() | rpl::on_next([=](int height) {
		const auto left = st::mainMenuAddAccountButton.iconLeft
			+ (st::settingsIconAdd.width() - size) / 2;
		state->userpic.setGeometry(left, (height - size) / 2, size, size);
	}, state->userpic.lifetime());
	state->userpic.paintRequest() | rpl::on_next([=] {
		auto p = QPainter(&state->userpic);
		user->paintUserpicLeft(p, state->view, 0, 0, size, size);
	}, state->userpic.lifetime());
	session->downloaderTaskFinished() | rpl::on_next([=] {
		state->userpic.update();
	}, state->userpic.lifetime());

	raw->setAcceptBoth(true);
	raw->clicks() | rpl::filter([](Qt::MouseButton which) {
		return (which == Qt::LeftButton);
	}) | rpl::on_next([=] {
		if (account == &controller->session().account()) {
			box->closeBox();
			return;
		}
		const auto weak = base::make_weak(account);
		CloseAndRun(box, [=] {
			if (const auto strong = weak.get()) {
				Core::App().domain().maybeActivate(strong);
			}
		});
	}, raw->lifetime());
	Ui::SetupButtonContextMenu(raw, &st::popupMenuWithIcons, [=](
			not_null<Ui::PopupMenu*> menu) {
		const auto addAction = Ui::Menu::CreateAddActionCallback(menu);
		AddHiddenAccountAction(addAction, controller, account);
	});
	return result;
}

void ListBox(
		not_null<Ui::GenericBox*> box,
		not_null<Window::SessionController*> controller) {
	box->setTitle(tr::lng_mg_hidden_accounts());
	box->setWidth(st::boxWideWidth);

	const auto container = box->verticalLayout();
	const auto rows = container->add(object_ptr<Ui::VerticalLayout>(
		container));
	const auto rebuild = [=] {
		rows->clear();
		const auto list = HiddenOrderedAccounts();
		if (list.empty()) {
			rows->add(
				object_ptr<Ui::FlatLabel>(
					rows,
					tr::lng_mg_hidden_empty(),
					st::boxLabel),
				st::boxRowPadding + QMargins(0, st::boxPadding.top(), 0, 0),
				style::al_top);
		} else {
			Ui::AddSkip(rows);
			for (const auto account : list) {
				rows->add(MakeAccountRow(rows, box, controller, account));
			}
			Ui::AddSkip(rows);
			Ui::AddDividerText(rows, tr::lng_mg_hidden_list_about());
		}
		rows->resizeToWidth(container->width());
	};
	rebuild();

	HiddenAccountsChanges() | rpl::on_next([=] {
		if (!HiddenAccountsUnlocked()) {
			box->closeBox();
		} else {
			rebuild();
		}
	}, box->lifetime());
	if (!HideHiddenAccountsOnLeave()) {
		box->addButton(tr::lng_mg_hidden_lock(), [] {
			crl::on_main(LockHiddenAccounts);
		});
	}
	box->addButton(tr::lng_close(), [=] { box->closeBox(); });
}

void HideNow(
		not_null<Window::SessionController*> controller,
		not_null<Main::Account*> account) {
	if (!CanHideAccount(account)) {
		controller->showToast(tr::lng_mg_hidden_keep_one(tr::now));
		return;
	}
	const auto leaving = !HiddenAccountsUnlocked()
		&& (account == &controller->session().account());
	const auto weak = base::make_weak(controller);
	SetAccountHidden(account, true);
	if (const auto strong = weak.get(); strong && !leaving) {
		strong->showToast(tr::lng_mg_hidden_hidden_toast(tr::now));
	}
}

void RequestHide(
		not_null<Window::SessionController*> controller,
		not_null<Main::Account*> account) {
	if (!CanHideAccount(account)) {
		controller->showToast(tr::lng_mg_hidden_keep_one(tr::now));
		return;
	} else if (HasHiddenAccountsCode()) {
		HideNow(controller, account);
		return;
	}
	const auto weak = base::make_weak(account);
	controller->show(Box(CreateCodeBox, false, crl::guard(controller, [=] {
		if (const auto strong = weak.get()) {
			HideNow(controller, strong);
		}
	})));
}

} // namespace

void ShowHiddenAccountsSettings(
		not_null<Window::SessionController*> controller) {
	const auto open = crl::guard(controller, [=] {
		controller->show(Box(SettingsBox, controller));
	});
	if (HasHiddenAccountsCode()) {
		controller->show(Box(CodeBox, open));
	} else {
		controller->show(Box(CreateCodeBox, false, open));
	}
}

bool ShowHiddenAccountsList(
		not_null<Window::SessionController*> controller) {
	if (!HasHiddenAccountsCode()) {
		return false;
	}
	controller->show(Box(CodeBox, crl::guard(controller, [=] {
		controller->show(Box(ListBox, controller));
	})));
	return true;
}

Fn<bool()> SetupHiddenAccountsHold(
		not_null<Ui::RpWidget*> button,
		not_null<Window::SessionController*> controller) {
	struct State {
		base::Timer timer;
		bool opened = false;
	};
	const auto state = button->lifetime().make_state<State>();
	state->timer.setCallback([=] {
		state->opened = ShowHiddenAccountsList(controller);
	});
	base::install_event_filter(button, [=](not_null<QEvent*> e) {
		const auto type = e->type();
		if (type == QEvent::MouseButtonPress) {
			const auto which = static_cast<QMouseEvent*>(e.get())->button();
			if (which == Qt::LeftButton) {
				state->opened = false;
				state->timer.callOnce(kHoldDuration);
			}
		} else if (type == QEvent::MouseMove) {
			const auto pos = static_cast<QMouseEvent*>(e.get())->pos();
			if (!button->rect().contains(pos)) {
				state->timer.cancel();
			}
		} else if (type == QEvent::MouseButtonRelease
			|| type == QEvent::Leave) {
			state->timer.cancel();
		}
		return base::EventFilterResult::Continue;
	});
	return [=] {
		return base::take(state->opened);
	};
}

void AddHiddenAccountAction(
		const Ui::Menu::MenuCallback &addAction,
		not_null<Window::SessionController*> controller,
		not_null<Main::Account*> account) {
	const auto weak = base::make_weak(account);
	const auto later = [=](Fn<void(not_null<Main::Account*>)> action) {
		return [=] {
			crl::on_main(controller.get(), [=] {
				if (const auto strong = weak.get()) {
					action(strong);
				}
			});
		};
	};
	if (IsHiddenAccount(account)) {
		addAction(tr::lng_mg_hidden_show(tr::now), later([=](
				not_null<Main::Account*> target) {
			SetAccountHidden(target, false);
			controller->showToast(tr::lng_mg_hidden_shown_toast(tr::now));
		}), &st::menuIconShowInChat);
	} else {
		addAction(tr::lng_mg_hidden_hide(tr::now), later([=](
				not_null<Main::Account*> target) {
			RequestHide(controller, target);
		}), &st::menuIconStealth);
	}
}

void AddHiddenAccountMark(not_null<Ui::RpWidget*> button) {
	const auto icon = &st::menuIconStealth;
	const auto mark = Ui::CreateChild<Ui::RpWidget>(button.get());
	mark->setAttribute(Qt::WA_TransparentForMouseEvents);
	mark->resize(icon->size());
	button->sizeValue() | rpl::on_next([=](QSize size) {
		mark->moveToRight(
			st::mainMenuAddAccountButton.padding.right(),
			(size.height() - mark->height()) / 2,
			size.width());
	}, mark->lifetime());
	mark->paintRequest() | rpl::on_next([=] {
		auto p = QPainter(mark);
		icon->paint(p, 0, 0, mark->width());
	}, mark->lifetime());
	mark->show();
}

void OpenAccountFromLogin(not_null<Main::Account*> account) {
	if (!IsConcealedAccount(account)) {
		Core::App().domain().activate(account);
		return;
	}
	const auto window = Core::App().activePrimaryWindow();
	if (!window) {
		return;
	}
	const auto weak = base::make_weak(account);
	window->show(Box(CodeBox, [=] {
		if (const auto strong = weak.get()) {
			Core::App().domain().activate(strong);
		}
	}));
}

} // namespace Mg
