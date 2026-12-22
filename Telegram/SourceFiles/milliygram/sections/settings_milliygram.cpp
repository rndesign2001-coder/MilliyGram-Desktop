/*
This file is part of MilliyGram Desktop,
an unofficial Telegram client based on Telegram Desktop.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#include "milliygram/sections/settings_milliygram.h"

#include "milliygram/mg_options.h"
#include "milliygram/mg_templates.h"
#include "milliygram/mg_text.h"
#include "milliygram/mg_update.h"
#include "milliygram/chat_lock.h"
#include "milliygram/chat_lock_box.h"
#include "milliygram/hidden_accounts_box.h"
#include "milliygram/message_cache.h"
#include "milliygram/reminder.h"
#include "milliygram/saved_history.h"
#include "main/main_session.h"
#include "main/main_session_settings.h"
#include "media/audio/media_audio_track.h"
#include "base/timer.h"
#include "data/data_auto_download.h"
#include "data/data_session.h"
#include "data/data_peer.h"
#include "lang/lang_keys.h"
#include "core/click_handler_types.h"
#include "ui/boxes/confirm_box.h"
#include "ui/layers/generic_box.h"
#include "ui/widgets/fields/input_field.h"
#include "ui/widgets/fields/password_input.h"
#include "ui/widgets/labels.h"
#include "ui/rp_widget.h"
#include "ui/text/format_values.h"
#include "ui/ui_utility.h"
#include "settings/settings_builder.h"
#include "styles/style_boxes.h"
#include "styles/style_layers.h"
#include "settings/settings_common.h"
#include "settings/settings_common_session.h"
#include "settings/sections/settings_main.h"
#include "ui/vertical_list.h"
#include "ui/widgets/buttons.h"
#include "ui/widgets/checkbox.h"
#include "ui/wrap/vertical_layout.h"
#include "window/window_session_controller.h"
#include "styles/style_menu_icons.h"
#include "styles/style_settings.h"
#include "styles/style_share_box.h"
#include "styles/style_widgets.h"

namespace Settings {
namespace {

using namespace Builder;

[[nodiscard]] QString ControlId(const QString &name) {
	return u"milliygram/"_q + name;
}

// Every MilliyGram row goes through these two helpers so that each one gets a
// stable id: that is what makes it findable in settings search.
Ui::SettingsButton *AddToggle(
		SectionBuilder &builder,
		const QString &name,
		rpl::producer<QString> title,
		const style::icon *icon,
		QStringList keywords,
		Fn<bool()> checked,
		Fn<void(bool)> set,
		rpl::producer<bool> value) {
	const auto id = ControlId(name);
	const auto button = builder.addButton({
		.id = id,
		.title = std::move(title),
		.icon = { icon },
		.toggled = std::move(value),
		.keywords = std::move(keywords),
	});
	if (!button) {
		return nullptr;
	}
	button->toggledValue(
	) | rpl::filter([=](bool now) {
		return (now != checked());
	}) | rpl::on_next([=](bool now) {
		set(now);
	}, button->lifetime());
	return button;
}

Ui::SettingsButton *AddAction(
		SectionBuilder &builder,
		const QString &name,
		rpl::producer<QString> title,
		const style::icon *icon,
		QStringList keywords,
		Fn<void()> click) {
	const auto id = ControlId(name);
	const auto button = builder.addButton({
		.id = id,
		.title = std::move(title),
		.icon = { icon },
		.onClick = std::move(click),
		.keywords = std::move(keywords),
	});
	return button;
}

void BuildMessagesRows(SectionBuilder &builder) {
	const auto controller = builder.controller();
	const auto session = builder.session();

	builder.addSkip();
	builder.addSubsectionTitle(tr::lng_mg_section_messages());

	AddToggle(
		builder,
		u"save_deleted"_q,
		tr::lng_mg_save_deleted_msg(),
		&st::menuIconRestore,
		{ u"deleted"_q, u"messages"_q, u"save"_q },
		[] { return Mg::Get().saveDeletedMsg(); },
		[](bool value) { Mg::Get().setSaveDeletedMsg(value); },
		Mg::Get().saveDeletedMsgValue());

	AddToggle(
		builder,
		u"save_edit_history"_q,
		tr::lng_mg_save_edit_history(),
		&st::menuIconEdit,
		{ u"edit"_q, u"history"_q, u"messages"_q },
		[] { return Mg::Get().saveEditHistory(); },
		[](bool value) { Mg::Get().setSaveEditHistory(value); },
		Mg::Get().saveEditHistoryValue());

	AddToggle(
		builder,
		u"deleted_tint"_q,
		tr::lng_mg_deleted_tint(),
		&st::menuIconPalette,
		{ u"deleted"_q, u"color"_q, u"red"_q },
		[] { return Mg::Get().deletedTint(); },
		[](bool value) { Mg::Get().setDeletedTint(value); },
		Mg::Get().deletedTintValue());

	// The size of the account's saved history on its row, as on Android,
	// measured again once it is cleared, with its cache of messages.
	const auto cleared = std::make_shared<rpl::event_stream<>>();
	auto filesSize = rpl::single(rpl::empty) | rpl::then(
		cleared->events()
	) | rpl::map([=] {
		return Mg::SavedHistorySize(session);
	});
	builder.addButton({
		.id = ControlId(u"clear_saved_history"_q),
		.title = tr::lng_mg_saved_history_clear(),
		.icon = { &st::menuIconClear },
		.label = rpl::combine(
			std::move(filesSize),
			Mg::GetMessageCache(session).sizeValue(),
			[](int64 files, int64 cache) {
				return Ui::FormatSizeText(files + cache);
			}),
		.onClick = [=] {
			if (!controller) {
				return;
			}
			controller->show(Ui::MakeConfirmBox({
				.text = tr::lng_mg_saved_history_clear_sure(),
				.confirmed = [=](Fn<void()> close) {
					Mg::ClearSavedHistory(session);
					cleared->fire({});
					controller->showToast(
						tr::lng_mg_saved_history_cleared(tr::now));
					close();
				},
				.confirmText = tr::lng_local_storage_clear(),
				.confirmStyle = &st::attentionBoxButton,
			}));
		},
		.keywords = { u"clear"_q, u"deleted"_q, u"edit"_q, u"history"_q },
	});

	builder.addSkip();
	builder.addDivider();
}

void BuildStopAutoDownloadRow(SectionBuilder &builder) {
	const auto session = builder.session();

	builder.addSkip();
	builder.addSubsectionTitle(tr::lng_mg_section_data());

	// Directly drive Telegram's own auto-download config — the same one under
	// Settings > Advanced > Automatic media download. Turning the toggle on
	// forces every type (photo/video/file/...) off for every source (private/
	// group/channel); turning it off restores the user's previous config.
	const auto apply = [=](bool stop) {
		using Full = Data::AutoDownload::Full;
		auto &settings = session->settings();
		if (stop) {
			const auto serialized = settings.autoDownload().serialize();
			Mg::Get().setAutoDownloadBackup(
				QString::fromLatin1(serialized.toBase64()));
			settings.autoDownload() = Full::FullDisabled();
		} else {
			const auto raw = QByteArray::fromBase64(
				Mg::Get().autoDownloadBackup().toLatin1());
			auto restored = Full();
			if (!raw.isEmpty() && restored.setFromSerialized(raw)) {
				settings.autoDownload() = std::move(restored);
			} else {
				// No backup — re-enable every source/type at the max limit.
				auto full = Full();
				for (auto s = 0; s != Data::AutoDownload::kSourcesCount; ++s) {
					for (auto t = 0; t != Data::AutoDownload::kTypesCount; ++t) {
						full.setBytesLimit(
							static_cast<Data::AutoDownload::Source>(s),
							static_cast<Data::AutoDownload::Type>(t),
							Data::AutoDownload::kMaxBytesLimit);
					}
				}
				settings.autoDownload() = std::move(full);
			}
		}
		session->saveSettingsDelayed();
	};

	AddToggle(
		builder,
		u"stop_auto_download"_q,
		tr::lng_mg_stop_auto_download(),
		&st::menuIconDownloadOff,
		{ u"download"_q, u"auto"_q, u"media"_q, u"traffic"_q },
		[] { return Mg::Get().stopAutoDownload(); },
		[=](bool value) {
			Mg::Get().setStopAutoDownload(value);
			apply(value);
		},
		Mg::Get().stopAutoDownloadValue());

	builder.addSkip();
	builder.addDivider();
}

void BuildStoriesRows(SectionBuilder &builder) {
	builder.addSkip();
	builder.addSubsectionTitle(tr::lng_mg_section_stories());

	AddToggle(
		builder,
		u"hide_stories"_q,
		tr::lng_mg_hide_stories(),
		&st::menuIconStoriesArchive,
		{ u"stories"_q, u"hide"_q },
		[] { return Mg::Get().hideStories(); },
		[](bool value) { Mg::Get().setHideStories(value); },
		Mg::Get().hideStoriesValue());

	AddToggle(
		builder,
		u"story_ghost"_q,
		tr::lng_mg_story_ghost(),
		&st::menuIconStealth,
		{ u"stories"_q, u"ghost"_q, u"anonymous"_q, u"stealth"_q },
		[] { return Mg::Get().ghostStory(); },
		[](bool value) { Mg::Get().setGhostStory(value); },
		Mg::Get().ghostStoryValue());

	builder.addSkip();
	builder.addDividerText(tr::lng_mg_story_ghost_about());
}

void BuildInterfaceRows(SectionBuilder &builder) {
	builder.addSkip();
	builder.addSubsectionTitle(tr::lng_mg_section_interface());

	AddToggle(
		builder,
		u"hide_folder_tabs"_q,
		tr::lng_mg_hide_folder_tabs(),
		&st::menuIconShowInChat,
		{ u"folder"_q, u"tabs"_q, u"filters"_q, u"hide"_q },
		[] { return Mg::Get().hideFolderTabs(); },
		[](bool value) { Mg::Get().setHideFolderTabs(value); },
		Mg::Get().hideFolderTabsValue());

	AddToggle(
		builder,
		u"avatar_opens_profile"_q,
		tr::lng_mg_avatar_profile(),
		&st::menuIconProfile,
		{ u"avatar"_q, u"profile"_q, u"userpic"_q },
		[] { return Mg::Get().avatarOpensProfile(); },
		[](bool value) { Mg::Get().setAvatarOpensProfile(value); },
		Mg::Get().avatarOpensProfileValue());

	AddToggle(
		builder,
		u"show_seconds"_q,
		tr::lng_mg_show_seconds(),
		&st::menuIconReschedule,
		{ u"seconds"_q, u"time"_q, u"clock"_q },
		[] { return Mg::Get().showSeconds(); },
		[](bool value) { Mg::Get().setShowSeconds(value); },
		Mg::Get().showSecondsValue());

	builder.addSkip();
	builder.addDividerText(tr::lng_mg_avatar_profile_about());
}

void BuildConfirmSendRows(SectionBuilder &builder) {
	builder.addSkip();
	builder.addSubsectionTitle(tr::lng_mg_section_confirm());

	AddToggle(
		builder,
		u"confirm_voice"_q,
		tr::lng_mg_confirm_voice_toggle(),
		&st::menuIconUnmute,
		{ u"confirm"_q, u"voice"_q },
		[] { return Mg::Get().confirmVoice(); },
		[](bool value) { Mg::Get().setConfirmVoice(value); },
		Mg::Get().confirmVoiceValue());

	AddToggle(
		builder,
		u"confirm_sticker"_q,
		tr::lng_mg_confirm_sticker_toggle(),
		&st::menuIconStickers,
		{ u"confirm"_q, u"sticker"_q },
		[] { return Mg::Get().confirmSticker(); },
		[](bool value) { Mg::Get().setConfirmSticker(value); },
		Mg::Get().confirmStickerValue());

	AddToggle(
		builder,
		u"confirm_gif"_q,
		tr::lng_mg_confirm_gif_toggle(),
		&st::menuIconGif,
		{ u"confirm"_q, u"gif"_q },
		[] { return Mg::Get().confirmGif(); },
		[](bool value) { Mg::Get().setConfirmGif(value); },
		Mg::Get().confirmGifValue());

	builder.addSkip();
	builder.addDivider();
}

void MgAutoAnswerTextBox(not_null<Ui::GenericBox*> box) {
	box->setTitle(tr::lng_mg_auto_answer_text());

	const auto field = box->addRow(object_ptr<Ui::InputField>(
		box,
		st::shareComment,
		Ui::InputField::Mode::MultiLine,
		tr::lng_mg_auto_answer_placeholder()));
	field->setText(Mg::Get().autoAnswerText());
	field->setMaxLength(4096);
	box->setFocusCallback([=] { field->setFocusFast(); });

	box->addButton(tr::lng_settings_save(), [=] {
		Mg::Get().setAutoAnswerText(field->getLastText());
		box->closeBox();
	});
	box->addButton(tr::lng_cancel(), [=] { box->closeBox(); });
}

void BuildAutoAnswerRows(SectionBuilder &builder) {
	const auto controller = builder.controller();

	builder.addSkip();
	builder.addSubsectionTitle(tr::lng_mg_auto_answer_title());

	AddToggle(
		builder,
		u"auto_answer"_q,
		tr::lng_mg_auto_answer(),
		&st::menuIconReply,
		{ u"auto"_q, u"answer"_q, u"reply"_q },
		[] { return Mg::Get().autoAnswer(); },
		[](bool value) { Mg::Get().setAutoAnswer(value); },
		Mg::Get().autoAnswerValue());

	AddAction(
		builder,
		u"auto_answer_text"_q,
		tr::lng_mg_auto_answer_text(),
		&st::menuIconEdit,
		{ u"auto"_q, u"answer"_q, u"text"_q },
		[=] {
			if (controller) {
				controller->show(Box(MgAutoAnswerTextBox));
			}
		});
}

void MgReminderDelayBox(not_null<Ui::GenericBox*> box) {
	box->setTitle(tr::lng_mg_reminder_delay());

	const auto field = box->addRow(object_ptr<Ui::InputField>(
		box,
		st::defaultInputField,
		tr::lng_mg_reminder_delay_ph()));
	field->setText(QString::number(Mg::Get().messageReminderDelay()));
	box->setFocusCallback([=] { field->setFocusFast(); });

	box->addButton(tr::lng_settings_save(), [=] {
		const auto minutes = field->getLastText().trimmed().toInt();
		Mg::Get().setMessageReminderDelay(minutes > 0 ? minutes : 5);
		box->closeBox();
	});
	box->addButton(tr::lng_cancel(), [=] { box->closeBox(); });
}

[[nodiscard]] QString ReminderSoundName(Mg::ReminderSound sound) {
	switch (sound) {
	case Mg::ReminderSound::Alarm:
		return tr::lng_mg_reminder_sound_alarm(tr::now);
	case Mg::ReminderSound::Ringtone:
		return tr::lng_mg_reminder_sound_ringtone(tr::now);
	case Mg::ReminderSound::Signal:
		return tr::lng_mg_reminder_sound_signal(tr::now);
	case Mg::ReminderSound::Notification:
		break;
	}
	return tr::lng_mg_reminder_sound_notification(tr::now);
}

// Chosen like on Android: picking a sound saves it and plays it for a short
// listen, which stops with the box.
void MgReminderSoundBox(
		not_null<Ui::GenericBox*> box,
		not_null<Main::Session*> session) {
	constexpr auto kPreviewDuration = crl::time(2500);

	box->setTitle(tr::lng_mg_reminder_sound());

	const auto group = std::make_shared<Ui::RadiobuttonGroup>(
		int(Mg::Get().messageReminderSound()));
	for (const auto sound : {
			Mg::ReminderSound::Notification,
			Mg::ReminderSound::Alarm,
			Mg::ReminderSound::Ringtone,
			Mg::ReminderSound::Signal }) {
		box->addRow(object_ptr<Ui::Radiobutton>(
			box,
			group,
			int(sound),
			ReminderSoundName(sound)));
	}

	const auto preview = box->lifetime().make_state<
		std::unique_ptr<Media::Audio::Track>>();
	const auto stop = box->lifetime().make_state<base::Timer>([=] {
		*preview = nullptr;
	});
	group->setChangedCallback([=](int value) {
		const auto sound = Mg::ReminderSound(value);
		Mg::Get().setMessageReminderSound(sound);
		*preview = Mg::PreviewReminderSound(&session->data(), sound);
		stop->callOnce(kPreviewDuration);
	});

	box->addButton(tr::lng_box_ok(), [=] { box->closeBox(); });
}

void BuildMessageReminderRows(SectionBuilder &builder) {
	const auto controller = builder.controller();
	const auto session = builder.session();

	builder.addSkip();
	builder.addSubsectionTitle(tr::lng_mg_reminder_title());

	AddToggle(
		builder,
		u"reminder"_q,
		tr::lng_mg_reminder(),
		&st::menuIconUnmute,
		{ u"reminder"_q, u"unread"_q },
		[] { return Mg::Get().messageReminder(); },
		[](bool value) { Mg::Get().setMessageReminder(value); },
		Mg::Get().messageReminderValue());

	AddAction(
		builder,
		u"reminder_delay"_q,
		tr::lng_mg_reminder_delay(),
		&st::menuIconReschedule,
		{ u"reminder"_q, u"delay"_q, u"minutes"_q },
		[=] {
			if (controller) {
				controller->show(Box(MgReminderDelayBox));
			}
		});

	builder.addButton({
		.id = ControlId(u"reminder_sound"_q),
		.title = tr::lng_mg_reminder_sound(),
		.icon = { &st::menuIconSoundSelect },
		.label = Mg::Get().messageReminderSoundValue(
		) | rpl::map(ReminderSoundName),
		.onClick = [=] {
			if (controller) {
				controller->show(Box(MgReminderSoundBox, session));
			}
		},
		.keywords = { u"reminder"_q, u"sound"_q, u"alarm"_q },
	});
}

void BuildChatLockRows(SectionBuilder &builder) {
	const auto controller = builder.controller();

	builder.addSkip();
	builder.addSubsectionTitle(tr::lng_mg_chat_lock_section());

	AddAction(
		builder,
		u"chat_lock_password"_q,
		tr::lng_mg_chat_lock_change_common(),
		&st::menuIconLock,
		{ u"lock"_q, u"password"_q, u"passcode"_q },
		[=] {
			if (!controller) {
				return;
			}
			controller->show(Box(Mg::ChatLockCommonPasswordBox, [=] {
				controller->showToast(
					tr::lng_mg_chat_lock_changed(tr::now));
			}));
		});
}

void BuildHiddenAccountsRows(SectionBuilder &builder) {
	const auto controller = builder.controller();

	builder.addSkip();
	builder.addSubsectionTitle(tr::lng_mg_hidden_accounts());

	AddAction(
		builder,
		u"hidden_accounts"_q,
		tr::lng_mg_hidden_settings(),
		&st::menuIconStealth,
		{ u"hidden"_q, u"hide"_q, u"accounts"_q },
		[=] {
			if (controller) {
				Mg::ShowHiddenAccountsSettings(controller);
			}
		});
}

void BuildAutoAcceptJoinRows(SectionBuilder &builder) {
	builder.addSkip();
	builder.addSubsectionTitle(tr::lng_mg_section_channels());

	AddToggle(
		builder,
		u"auto_accept_join"_q,
		tr::lng_mg_auto_accept_join(),
		&st::menuIconInvite,
		{ u"join"_q, u"requests"_q, u"accept"_q, u"channels"_q },
		[] { return Mg::Get().autoAcceptJoin(); },
		[](bool value) { Mg::Get().setAutoAcceptJoin(value); },
		Mg::Get().autoAcceptJoinValue());

	builder.addSkip();
	builder.addDividerText(tr::lng_mg_auto_accept_join_about());
}

void BuildTemplatesRow(SectionBuilder &builder) {
	const auto controller = builder.controller();

	builder.addSkip();
	AddAction(
		builder,
		u"templates"_q,
		Mg::TrValue("Tezkor shablonlar"),
		&st::menuIconEdit,
		{ u"templates"_q, u"quick"_q, u"replies"_q },
		[=] { Mg::ShowTemplatesBox(controller, nullptr); });
	builder.addSkip();
	builder.addDividerText(Mg::TrValue("Ko'p yoziladigan gaplarni saqlang va "
		"chatdagi ⋮ menyudan bir bosishda yozish maydoniga qo'ying."));
}

void BuildUpdateRows(SectionBuilder &builder) {
	builder.addSkip();
	builder.addSubsectionTitle(Mg::TrValue("Yangilanish"));

	AddToggle(
		builder,
		u"update_check"_q,
		Mg::TrValue("Yangi versiyani tekshirish"),
		&st::menuIconDownload,
		{ u"update"_q, u"version"_q },
		[] { return Mg::UpdateCheckEnabled(); },
		[](bool value) { Mg::SetUpdateCheckEnabled(value); },
		Mg::UpdateCheckEnabledValue());

	AddAction(
		builder,
		u"update_now"_q,
		Mg::TrValue("Hozir tekshirish"),
		&st::menuIconRestore,
		{ u"update"_q, u"version"_q, u"check"_q },
		[] { Mg::CheckForUpdateNow(); });

	builder.addSkip();
	builder.addDividerText(Mg::TrValue("MilliyGram GitHub sahifasidan yangi "
		"versiya bor-yo'qligini so'raydi. Shaxsiy ma'lumot yuborilmaydi."));
}

void BuildSupportRows(SectionBuilder &builder) {
	builder.addSkip();
	builder.addSubsectionTitle(tr::lng_mg_section_support());

	AddAction(
		builder,
		u"support"_q,
		tr::lng_mg_support_report(),
		&st::menuIconReport,
		{ u"support"_q, u"help"_q, u"bug"_q, u"report"_q },
		[] { UrlClickHandler::Open(u"https://t.me/MilliyGramHelp"_q); });

	builder.addSkip();
	builder.addDividerText(tr::lng_mg_support_about());
}

class MgSection : public Section<MgSection> {
public:
	MgSection(
		QWidget *parent,
		not_null<Window::SessionController*> controller);

	[[nodiscard]] rpl::producer<QString> title() override;

private:
	void setupContent();
};

const auto kMeta = BuildHelper({
	.id = MgSection::Id(),
	.parentId = MainId(),
	.title = &tr::lng_mg_features,
	.icon = &st::menuIconShowInFolder,
}, [](SectionBuilder &builder) {
	BuildMessagesRows(builder);
	BuildTemplatesRow(builder);
	BuildStoriesRows(builder);
	BuildStopAutoDownloadRow(builder);
	BuildInterfaceRows(builder);
	BuildConfirmSendRows(builder);
	BuildAutoAnswerRows(builder);
	BuildMessageReminderRows(builder);
	BuildChatLockRows(builder);
	BuildHiddenAccountsRows(builder);
	BuildAutoAcceptJoinRows(builder);
	BuildUpdateRows(builder);
	BuildSupportRows(builder);
});

const SectionBuildMethod kMgSection = kMeta.build;

MgSection::MgSection(
	QWidget *parent,
	not_null<Window::SessionController*> controller)
: Section(parent, controller) {
	setupContent();
}

rpl::producer<QString> MgSection::title() {
	return tr::lng_mg_features();
}

void MgSection::setupContent() {
	const auto content = Ui::CreateChild<Ui::VerticalLayout>(this);
	build(content, kMgSection);
	Ui::ResizeFitChild(this, content);
}

} // namespace

Type MgId() {
	return MgSection::Id();
}

} // namespace Settings
