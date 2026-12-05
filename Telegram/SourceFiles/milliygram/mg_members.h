/*
This file is part of MilliyGram Desktop,
an unofficial Telegram client based on Telegram Desktop.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#pragma once

class PeerData;
class ChannelData;

namespace Window {
class SessionController;
} // namespace Window

namespace MilliyGram {

// A'zolarni boshqarish: guruh yoki kanal a'zolari (yangi qo'shilganlar tepada),
// belgilash (Ctrl+bosish, sichqoncha bilan sudrab oraliqni belgilash),
// tez belgilash, chiqarish, yozishni cheklash, boshqa guruhga qo'shish, CSV eksport.
[[nodiscard]] bool CanManageMembers(not_null<PeerData*> peer);
void ShowMembersManager(
	not_null<Window::SessionController*> controller,
	not_null<ChannelData*> channel);

} // namespace MilliyGram
