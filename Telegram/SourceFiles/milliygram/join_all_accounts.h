/*
This file is part of MilliyGram Desktop,
an unofficial Telegram client based on Telegram Desktop.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
/*
Join with all accounts — joins a public channel/group on every logged-in
account, resolving it per account (each needs its own access hash). The
current account joins too, first, when it isn't in it yet. The accounts join
one at a time, a few seconds apart, and a FLOOD_WAIT stops the run.
*/
#pragma once

class ChannelData;

namespace Window {
class SessionController;
} // namespace Window

namespace Mg {

void JoinChannelOnAllAccounts(
	not_null<Window::SessionController*> controller,
	not_null<ChannelData*> channel);

} // namespace Mg
