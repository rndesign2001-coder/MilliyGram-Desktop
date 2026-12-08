/*
This file is part of MilliyGram Desktop,
an unofficial Telegram client based on Telegram Desktop.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
/*
Per-chat "One-time voice" preference. When enabled for a chat, every new voice /
round-video recording in that chat defaults to Telegram's native view-once mode
(the record bar's TTL "once" button starts active), so the recipient can listen
or watch it only once. The user can still flip a single recording with the native
once button — this only changes the DEFAULT. Equivalent of the Android
OneTimeVoice engine.

Storage: JSON file at cWorkingDir()/tdata/milliygram_onetimevoice.json
*/
#pragma once

#include "data/data_peer_id.h"

#include <rpl/event_stream.h>

#include <map>

namespace Mg {

class OneTimeVoice final {
public:
	[[nodiscard]] static OneTimeVoice &Instance();

	[[nodiscard]] bool isEnabled(PeerId peerId) const;
	void setEnabled(PeerId peerId, bool enabled);
	bool toggle(PeerId peerId);

	[[nodiscard]] rpl::producer<> changes() const;

private:
	OneTimeVoice();
	~OneTimeVoice() = default;

	void load();
	void save();

	std::map<PeerId, bool> _enabled;
	rpl::event_stream<> _changes;
};

[[nodiscard]] inline OneTimeVoice &GetOneTimeVoice() {
	return OneTimeVoice::Instance();
}

} // namespace Mg
