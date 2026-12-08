/*
This file is part of MilliyGram Desktop,
an unofficial Telegram client based on Telegram Desktop.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#pragma once

#include "ui/widgets/menu/menu_add_action_callback.h"

namespace Main {
class Account;
} // namespace Main

namespace Ui {
class RpWidget;
} // namespace Ui

namespace Window {
class SessionController;
} // namespace Window

namespace Mg {

void ShowHiddenAccountsSettings(
	not_null<Window::SessionController*> controller);
[[nodiscard]] bool ShowHiddenAccountsList(
	not_null<Window::SessionController*> controller);
[[nodiscard]] Fn<bool()> SetupHiddenAccountsHold(
	not_null<Ui::RpWidget*> button,
	not_null<Window::SessionController*> controller);

void AddHiddenAccountAction(
	const Ui::Menu::MenuCallback &addAction,
	not_null<Window::SessionController*> controller,
	not_null<Main::Account*> account);
void AddHiddenAccountMark(not_null<Ui::RpWidget*> button);

void OpenAccountFromLogin(not_null<Main::Account*> account);

} // namespace Mg
