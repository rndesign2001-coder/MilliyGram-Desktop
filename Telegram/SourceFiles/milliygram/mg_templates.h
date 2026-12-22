/*
This file is part of MilliyGram Desktop,
an unofficial Telegram client based on Telegram Desktop.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#pragma once

namespace Data {
class Thread;
} // namespace Data

namespace Window {
class SessionController;
} // namespace Window

namespace Mg {

// Often used texts. A click puts one in the message field of the chat,
// without a chat the list can only be edited.
void ShowTemplatesBox(
	not_null<Window::SessionController*> controller,
	Data::Thread *thread);

} // namespace Mg
