/*
This file is part of MilliyGram Desktop,
an unofficial Telegram client based on Telegram Desktop.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#include "milliygram/chat_preview_state.h"

namespace Mg {

ChatPreviewState &ChatPreviewState::Instance() {
	static ChatPreviewState instance;
	return instance;
}

void ChatPreviewState::setActive(PeerId peerId) {
	_previewPeer = peerId;
}

void ChatPreviewState::clear() {
	_previewPeer = PeerId();
}

bool ChatPreviewState::isPreview(PeerId peerId) const {
	return _previewPeer && (_previewPeer == peerId);
}

} // namespace Mg
