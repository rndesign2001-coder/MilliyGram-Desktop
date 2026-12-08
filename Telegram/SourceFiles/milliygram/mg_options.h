/*
This file is part of MilliyGram Desktop,
an unofficial Telegram client based on Telegram Desktop.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
/*
Central settings store for MilliyGram features.
Equivalent of Android GhostVariable/Password singletons — but unified.
Storage: JSON file at cWorkingDir()/tdata/milliygram_features.json
*/
#pragma once

#include <rpl/event_stream.h>

#include <QtCore/QString>

namespace Mg {

// What the unread message reminder rings with (see milliygram/reminder.h).
enum class ReminderSound {
	Notification = 0,
	Alarm = 1,
	Ringtone = 2,
	Signal = 3,
};

class Settings final {
public:
	[[nodiscard]] static Settings &Instance();

	[[nodiscard]] bool ghostMode() const;
	void setGhostMode(bool value);
	[[nodiscard]] rpl::producer<bool> ghostModeChanges() const;
	[[nodiscard]] rpl::producer<bool> ghostModeValue() const;

	// Watch stories without marking them viewed. Ghost mode implies it.
	[[nodiscard]] bool ghostStory() const;
	void setGhostStory(bool value);
	[[nodiscard]] rpl::producer<bool> ghostStoryChanges() const;
	[[nodiscard]] rpl::producer<bool> ghostStoryValue() const;

	[[nodiscard]] bool saveDeletedMsg() const;
	void setSaveDeletedMsg(bool value);
	[[nodiscard]] rpl::producer<bool> saveDeletedMsgChanges() const;
	[[nodiscard]] rpl::producer<bool> saveDeletedMsgValue() const;

	[[nodiscard]] bool saveEditHistory() const;
	void setSaveEditHistory(bool value);
	[[nodiscard]] rpl::producer<bool> saveEditHistoryChanges() const;
	[[nodiscard]] rpl::producer<bool> saveEditHistoryValue() const;

	[[nodiscard]] bool hideFolderTabs() const;
	void setHideFolderTabs(bool value);
	[[nodiscard]] rpl::producer<bool> hideFolderTabsChanges() const;
	[[nodiscard]] rpl::producer<bool> hideFolderTabsValue() const;

	[[nodiscard]] bool hideStories() const;
	void setHideStories(bool value);
	[[nodiscard]] rpl::producer<bool> hideStoriesChanges() const;
	[[nodiscard]] rpl::producer<bool> hideStoriesValue() const;

	[[nodiscard]] bool stopAutoDownload() const;
	void setStopAutoDownload(bool value);
	[[nodiscard]] rpl::producer<bool> stopAutoDownloadChanges() const;
	[[nodiscard]] rpl::producer<bool> stopAutoDownloadValue() const;

	// Base64 of the user's native auto-download config, saved before we force
	// it all-off, so toggling the feature back off restores their settings.
	[[nodiscard]] QString autoDownloadBackup() const;
	void setAutoDownloadBackup(const QString &value);

	[[nodiscard]] bool confirmVoice() const;
	void setConfirmVoice(bool value);
	[[nodiscard]] rpl::producer<bool> confirmVoiceChanges() const;
	[[nodiscard]] rpl::producer<bool> confirmVoiceValue() const;

	[[nodiscard]] bool confirmSticker() const;
	void setConfirmSticker(bool value);
	[[nodiscard]] rpl::producer<bool> confirmStickerChanges() const;
	[[nodiscard]] rpl::producer<bool> confirmStickerValue() const;

	[[nodiscard]] bool confirmGif() const;
	void setConfirmGif(bool value);
	[[nodiscard]] rpl::producer<bool> confirmGifChanges() const;
	[[nodiscard]] rpl::producer<bool> confirmGifValue() const;

	[[nodiscard]] bool autoAnswer() const;
	void setAutoAnswer(bool value);
	[[nodiscard]] rpl::producer<bool> autoAnswerChanges() const;
	[[nodiscard]] rpl::producer<bool> autoAnswerValue() const;

	[[nodiscard]] QString autoAnswerText() const;
	void setAutoAnswerText(const QString &value);

	// Unread message reminder: if an incoming private message stays unread for
	// [messageReminderDelay] minutes, re-surface its notification once.
	[[nodiscard]] bool messageReminder() const;
	void setMessageReminder(bool value);
	[[nodiscard]] rpl::producer<bool> messageReminderChanges() const;
	[[nodiscard]] rpl::producer<bool> messageReminderValue() const;

	[[nodiscard]] int messageReminderDelay() const;
	void setMessageReminderDelay(int minutes);

	[[nodiscard]] ReminderSound messageReminderSound() const;
	void setMessageReminderSound(ReminderSound value);
	[[nodiscard]] rpl::producer<ReminderSound> messageReminderSoundValue() const;

	// Approve incoming join requests in chats where you can add members.
	[[nodiscard]] bool autoAcceptJoin() const;
	void setAutoAcceptJoin(bool value);
	[[nodiscard]] rpl::producer<bool> autoAcceptJoinChanges() const;
	[[nodiscard]] rpl::producer<bool> autoAcceptJoinValue() const;

	// Chat list: a click on a chat's avatar opens its profile.
	[[nodiscard]] bool avatarOpensProfile() const;
	void setAvatarOpensProfile(bool value);
	[[nodiscard]] rpl::producer<bool> avatarOpensProfileChanges() const;
	[[nodiscard]] rpl::producer<bool> avatarOpensProfileValue() const;

	// A kept deleted message's bubble is tinted red.
	[[nodiscard]] bool deletedTint() const;
	void setDeletedTint(bool value);
	[[nodiscard]] rpl::producer<bool> deletedTintValue() const;

	// Show seconds in clock times (chat list, message bubbles).
	[[nodiscard]] bool showSeconds() const;
	void setShowSeconds(bool value);
	[[nodiscard]] rpl::producer<bool> showSecondsChanges() const;
	[[nodiscard]] rpl::producer<bool> showSecondsValue() const;

private:
	Settings();
	~Settings() = default;

	void load();
	void save();

	bool _ghostStory = false;
	rpl::event_stream<bool> _ghostStoryChanges;

	bool _saveDeletedMsg = false;
	rpl::event_stream<bool> _saveDeletedMsgChanges;

	bool _saveEditHistory = false;
	rpl::event_stream<bool> _saveEditHistoryChanges;

	bool _hideFolderTabs = false;
	rpl::event_stream<bool> _hideFolderTabsChanges;

	bool _hideStories = false;
	rpl::event_stream<bool> _hideStoriesChanges;

	bool _stopAutoDownload = false;
	rpl::event_stream<bool> _stopAutoDownloadChanges;
	QString _autoDownloadBackup;

	bool _confirmVoice = false;
	rpl::event_stream<bool> _confirmVoiceChanges;

	bool _confirmSticker = false;
	rpl::event_stream<bool> _confirmStickerChanges;

	bool _confirmGif = false;
	rpl::event_stream<bool> _confirmGifChanges;

	bool _autoAnswer = false;
	rpl::event_stream<bool> _autoAnswerChanges;
	QString _autoAnswerText;

	bool _messageReminder = false;
	rpl::event_stream<bool> _messageReminderChanges;
	int _messageReminderDelay = 5;
	ReminderSound _messageReminderSound = ReminderSound::Notification;
	rpl::event_stream<ReminderSound> _messageReminderSoundChanges;

	bool _autoAcceptJoin = false;
	rpl::event_stream<bool> _autoAcceptJoinChanges;

	bool _avatarOpensProfile = false;
	rpl::event_stream<bool> _avatarOpensProfileChanges;

	bool _deletedTint = true;
	rpl::event_stream<bool> _deletedTintChanges;

	bool _showSeconds = false;
	rpl::event_stream<bool> _showSecondsChanges;

};

[[nodiscard]] inline Settings &Get() {
	return Settings::Instance();
}

} // namespace Mg
