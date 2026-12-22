/*
This file is part of MilliyGram Desktop,
an unofficial Telegram client based on Telegram Desktop.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#pragma once

#include "ui/click_handler.h"

namespace Ui {
class PopupMenu;
class Show;
} // namespace Ui

namespace Mg {

// Copies the caption of the inline button under the cursor.
void AddCopyButtonTextAction(
	not_null<Ui::PopupMenu*> menu,
	const ClickHandlerPtr &link);

// Shows the message text in another Uzbek script.
void AddConvertScriptAction(
	not_null<Ui::PopupMenu*> menu,
	std::shared_ptr<Ui::Show> show,
	const QString &text);

} // namespace Mg
