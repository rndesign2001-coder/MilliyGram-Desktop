/*
This file is part of MilliyGram Desktop,
an unofficial Telegram client based on Telegram Desktop.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
/*
Boxes for the per-chat lock (see milliygram/chat_lock):
 - ChatLockUnlockBox: asks for the passcode when a locked chat is opened.
 - ChatLockChoiceBox: "Common password" vs "Separate password" picker shown when
   locking a chat for the first time.
 - ChatLockCreateBox: sets a new passcode (enter + confirm) for the chat.
*/
#pragma once

#include "base/object_ptr.h"
#include "data/data_peer_id.h"

namespace Ui {
class GenericBox;
} // namespace Ui

namespace Mg {

// Verify the passcode to reveal a locked chat. Calls [onUnlocked] on success
// (the chat is also marked unlocked for the rest of the session).
void ChatLockUnlockBox(
	not_null<Ui::GenericBox*> box,
	PeerId peerId,
	Fn<void()> onUnlocked);

// The same check before the lock is removed or the chat's own password is
// changed from a menu, where the chat may not have been opened.
void ChatLockVerifyBox(
	not_null<Ui::GenericBox*> box,
	PeerId peerId,
	Fn<void()> onVerified);

// Pick how to lock a chat: [onChoose](true) for a separate per-chat passcode,
// [onChoose](false) for the shared common passcode.
void ChatLockChoiceBox(
	not_null<Ui::GenericBox*> box,
	Fn<void(bool individual)> onChoose);

// Create a passcode (enter + confirm) and lock the chat with it. [individual]
// selects the per-chat bucket; otherwise the common passcode is (re)set.
// Calls [onDone] after the lock is saved.
void ChatLockCreateBox(
	not_null<Ui::GenericBox*> box,
	PeerId peerId,
	bool individual,
	Fn<void()> onDone);

// Change the shared/common passcode itself (not tied to locking a chat). Every
// chat on the common passcode immediately uses the new one. When there is one
// already, it is asked for first. [onDone] runs after.
void ChatLockCommonPasswordBox(
	not_null<Ui::GenericBox*> box,
	Fn<void()> onDone);

} // namespace Mg
