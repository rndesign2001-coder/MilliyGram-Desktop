/*
This file is part of MilliyGram Desktop,
an unofficial Telegram client based on Telegram Desktop.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
/*
A real, full-screen section (not a dialog) that shows the saved edit history of
a message as chat-style bubbles, with the edit time in the bottom-right corner
of each bubble. Equivalent of the Android message_history screen.
*/
#pragma once

#include "data/data_msg_id.h"

class PeerData;

namespace Window {
class SessionController;
} // namespace Window

namespace Mg {

// Pushes the edit-history screen onto the navigation stack.
void ShowEditHistory(
	not_null<Window::SessionController*> controller,
	not_null<PeerData*> peer,
	MsgId msgId);

} // namespace Mg
