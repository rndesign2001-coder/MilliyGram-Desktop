/*
This file is part of MilliyGram Desktop,
an unofficial Telegram client based on Telegram Desktop.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
/*
A chat's "Deleted messages" screen (Android DeletedMessagesScreen): the
messages others deleted in it, kept on this device, newest first, also the
ones that no longer show in the chat. Each can be copied or deleted for
good, and all of them cleared at once.
*/
#pragma once

class PeerData;

namespace Window {
class SessionController;
} // namespace Window

namespace Mg {

void ShowDeletedMessages(
	not_null<Window::SessionController*> controller,
	not_null<PeerData*> peer);

} // namespace Mg
