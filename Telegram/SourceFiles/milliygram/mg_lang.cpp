/*
This file is part of MilliyGram Desktop,
an unofficial Telegram client based on Telegram Desktop.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#include "milliygram/mg_lang.h"

#include "lang/lang_instance.h"
#include "lang/lang_keys.h"

#include <vector>

namespace Mg {
namespace {

using Entry = std::pair<QString, QString>;
using Table = std::vector<Entry>;

const Table &Uzbek() {
	static const auto data = Table{
		{ u"lng_mg_deleted_tint"_q, u"Oʻchirilgan xabarni rang bilan ajratish"_q },
		{ u"lng_mg_section_support"_q, u"Yordam"_q },
		{ u"lng_mg_support_report"_q, u"Yordam xizmatiga xatoni xabar berish"_q },
		{ u"lng_mg_support_about"_q, u"MilliyGram yordam guruhi ochiladi. Nima boʻlganini yozing, iloji boʻlsa skrinshot ham qoʻshing."_q },
		{ u"lng_mg_features"_q, u"MilliyGram imkoniyatlari"_q },
		{ u"lng_mg_section_messages"_q, u"Xabarlar"_q },
		{ u"lng_mg_save_deleted_msg"_q, u"Oʻchirilgan xabarlarni saqlash"_q },
		{ u"lng_mg_deleted_by_other"_q, u"Oʻchirilgan"_q },
		{ u"lng_mg_deleted_by_me"_q, u"Men tarafdan oʻchirilgan"_q },
		{ u"lng_mg_deleted_by_channel"_q, u"Kanal tomonidan oʻchirilgan"_q },
		{ u"lng_mg_save_edit_history"_q, u"Tahrir tarixini saqlash"_q },
		{ u"lng_mg_saved_history_clear"_q, u"Saqlangan tarixni tozalash"_q },
		{ u"lng_mg_saved_history_clear_sure"_q, u"Bu qurilma shu hisob uchun saqlagan oʻchirilgan xabarlar va tahrir tarixi oʻchirib tashlansinmi?\n\nKeyin bu amalni bekor qilib boʻlmaydi."_q },
		{ u"lng_mg_saved_history_cleared"_q, u"Saqlangan tarix tozalandi."_q },
		{ u"lng_mg_deleted_messages"_q, u"Oʻchirilgan xabarlar"_q },
		{ u"lng_mg_deleted_messages_empty"_q, u"Hozircha oʻchirilgan xabarlar yoʻq"_q },
		{ u"lng_mg_deleted_messages_empty_about"_q, u"“Oʻchirilgan xabarlarni saqlash” yoqilgan paytda bu chatda boshqalar oʻchirgan xabarlar shu yerda chiqadi."_q },
		{ u"lng_mg_deleted_messages_clear"_q, u"Hammasini tozalash"_q },
		{ u"lng_mg_deleted_messages_clear_sure"_q, u"Bu chatning saqlangan oʻchirilgan xabarlari qurilmangizdan olib tashlanadi.\n\nKeyin bu amalni bekor qilib boʻlmaydi."_q },
		{ u"lng_mg_deleted_messages_forget"_q, u"Butunlay oʻchirish"_q },
		{ u"lng_mg_deleted_messages_forget_sure"_q, u"Bu xabar chatdan va saqlangan tarixdan butunlay oʻchirilsinmi?"_q },
		{ u"lng_mg_edit_history"_q, u"Tahrirlar tarixi"_q },
		{ u"lng_mg_edit_history_empty"_q, u"Hozircha tahrirlar tarixi yoʻq"_q },
		{ u"lng_mg_edit_history_empty_about"_q, u"Faqat funksiya yoqilganidan keyingi tahrirlar saqlanadi."_q },
		{ u"lng_mg_save_story"_q, u"Hikoyani saqlash"_q },
		{ u"lng_mg_section_data"_q, u"Maʼlumotlar"_q },
		{ u"lng_mg_stop_auto_download"_q, u"Avtomatik yuklab olishni toʻxtatish"_q },
		{ u"lng_mg_chat_preview"_q, u"Razm solish (oʻqilmasdan)"_q },
		{ u"lng_mg_section_interface"_q, u"Interfeys"_q },
		{ u"lng_mg_hide_folder_tabs"_q, u"Jild yorliqlarini berkitish"_q },
		{ u"lng_mg_section_stories"_q, u"Hikoyalar"_q },
		{ u"lng_mg_hide_stories"_q, u"Hikoyalarni berkitish"_q },
		{ u"lng_mg_story_ghost"_q, u"Hikoyalarni yashirin koʻrish"_q },
		{ u"lng_mg_story_ghost_about"_q, u"Yoqilganda, hikoya egalari siz ularning hikoyasini koʻrganingizni bilmaydi. Sharpa rejimida bu allaqachon yoqilgan boʻladi."_q },
		{ u"lng_mg_section_confirm"_q, u"Yuborishdan oldin tasdiqlash"_q },
		{ u"lng_mg_confirm_voice_toggle"_q, u"Ovozli xabarlarni tasdiqlash"_q },
		{ u"lng_mg_confirm_sticker_toggle"_q, u"Stikerlarni tasdiqlash"_q },
		{ u"lng_mg_confirm_gif_toggle"_q, u"GIFlarni tasdiqlash"_q },
		{ u"lng_mg_confirm_voice"_q, u"Ushbu ovozli xabar yuborilsinmi?"_q },
		{ u"lng_mg_confirm_sticker"_q, u"Ushbu stiker yuborilsinmi?"_q },
		{ u"lng_mg_confirm_gif"_q, u"Ushbu GIF yuborilsinmi?"_q },
		{ u"lng_mg_one_time_voice"_q, u"Bir martalik ovoz va video"_q },
		{ u"lng_mg_one_time_voice_on"_q, u"Bir martalik ovoz va video: yoqilgan ✓"_q },
		{ u"lng_mg_auto_answer_title"_q, u"Avtomatik javob"_q },
		{ u"lng_mg_auto_answer"_q, u"Kiruvchi chatlarga avtomatik javob"_q },
		{ u"lng_mg_auto_answer_text"_q, u"Avtomatik javob matni"_q },
		{ u"lng_mg_auto_answer_placeholder"_q, u"Yangi chatlarga avtomatik yuboriladigan javob"_q },
		{ u"lng_mg_join_requests"_q, u"Qoʻshilish soʻrovlari"_q },
		{ u"lng_mg_join_requests_count#one"_q, u"{count} kishi qoʻshilishni kutmoqda."_q },
		{ u"lng_mg_join_requests_count#other"_q, u"{count} kishi qoʻshilishni kutmoqda."_q },
		{ u"lng_mg_join_requests_none"_q, u"Kutilayotgan soʻrovlar yoʻq."_q },
		{ u"lng_mg_join_requests_approve"_q, u"Hammasini qabul qilish"_q },
		{ u"lng_mg_join_requests_decline"_q, u"Hammasini rad etish"_q },
		{ u"lng_mg_join_requests_approved"_q, u"Soʻrovlar qabul qilindi."_q },
		{ u"lng_mg_join_requests_declined"_q, u"Soʻrovlar rad etildi."_q },
		{ u"lng_mg_join_requests_error"_q, u"Nimadir xato ketdi."_q },
		{ u"lng_mg_section_channels"_q, u"Kanallar"_q },
		{ u"lng_mg_auto_accept_join"_q, u"Soʻrovlarni avtomatik qabul qilish"_q },
		{ u"lng_mg_auto_accept_join_about"_q, u"Siz aʼzo qoʻsha oladigan kanal va guruhlarga kelgan qoʻshilish soʻrovlarini avtomatik tasdiqlaydi."_q },
		{ u"lng_mg_join_all_accounts"_q, u"Barcha hisoblar bilan qoʻshilish"_q },
		{ u"lng_mg_join_all_progress"_q, u"Barcha hisoblar bilan qoʻshilmoqda…"_q },
		{ u"lng_mg_join_all_none"_q, u"Qoʻshilish uchun boshqa hisob yoʻq."_q },
		{ u"lng_mg_join_all_done#one"_q, u"{count} ta hisob qoʻshildi."_q },
		{ u"lng_mg_join_all_done#other"_q, u"{count} ta hisob qoʻshildi."_q },
		{ u"lng_mg_hidden_accounts"_q, u"Yashirin akkauntlar"_q },
		{ u"lng_mg_hidden_settings"_q, u"Yashirin akkauntlar sozlamalari"_q },
		{ u"lng_mg_hidden_about_off"_q, u"Akkauntlarni roʻyxatdan yashiring. Ularni faqat kodingiz bilan ochish mumkin."_q },
		{ u"lng_mg_hidden_create_about"_q, u"Kod tanlang. Yashirin akkauntlarni shu kod bilan ochasiz."_q },
		{ u"lng_mg_hidden_about_on"_q, u"Ochish uchun asosiy menyudagi akkaunt qoʻshish tugmasini bosib turing."_q },
		{ u"lng_mg_hidden_enter_code"_q, u"Kodni kiriting"_q },
		{ u"lng_mg_hidden_repeat_code"_q, u"Kodni takrorlang"_q },
		{ u"lng_mg_hidden_forgot"_q, u"Kodni unutsangiz, boshqa qurilmadan shu akkauntdan chiqib, qayta kiring."_q },
		{ u"lng_mg_hidden_change_code"_q, u"Kodni oʻzgartirish"_q },
		{ u"lng_mg_hidden_code_changed"_q, u"Kod oʻzgartirildi"_q },
		{ u"lng_mg_hidden_hide_on_leave"_q, u"Ilovadan chiqqanda yashirish"_q },
		{ u"lng_mg_hidden_hide_on_leave_about"_q, u"Yoqiq boʻlsa, MilliyGramʼdan chiqishingiz bilanoq, shuningdek kompyuter yoki MilliyGram qulflanganda yashirin akkauntlar yopiladi. Oʻchiq boʻlsa, ular ochiq qoladi, ilova qayta ishga tushganda ham, toki ularni yashirin akkauntlar roʻyxatida yopmaguningizcha."_q },
		{ u"lng_mg_hidden_turn_off"_q, u"Yashirin akkauntlarni oʻchirish"_q },
		{ u"lng_mg_hidden_turn_off_about"_q, u"Barcha yashirin akkauntlar yana koʻrinadi va kod oʻchiriladi."_q },
		{ u"lng_mg_hidden_turn_off_button"_q, u"Oʻchirish"_q },
		{ u"lng_mg_hidden_hide"_q, u"Akkauntni yashirish"_q },
		{ u"lng_mg_hidden_show"_q, u"Akkauntni koʻrsatish"_q },
		{ u"lng_mg_hidden_hidden_toast"_q, u"Akkaunt yashirildi"_q },
		{ u"lng_mg_hidden_shown_toast"_q, u"Akkaunt yana koʻrinadi"_q },
		{ u"lng_mg_hidden_keep_one"_q, u"Kamida bitta akkaunt ochiq qolishi kerak."_q },
		{ u"lng_mg_hidden_empty"_q, u"Hozircha yashirin akkauntlar yoʻq"_q },
		{ u"lng_mg_hidden_list_about"_q, u"Bosing: akkauntga oʻtish. Oʻng tugma bilan bosing: roʻyxatga qaytarish."_q },
		{ u"lng_mg_hidden_lock"_q, u"Yashirin akkauntlarni yopish"_q },
		{ u"lng_mg_chat_lock"_q, u"Chatni qulflash"_q },
		{ u"lng_mg_chat_unlock"_q, u"Chat qulfini ochish"_q },
		{ u"lng_mg_chat_locked"_q, u"Chat qulflandi"_q },
		{ u"lng_mg_chat_unlocked"_q, u"Chat qulfi ochildi"_q },
		{ u"lng_mg_chat_lock_title"_q, u"Qulflangan chat"_q },
		{ u"lng_mg_chat_lock_enter"_q, u"Kirish kodi"_q },
		{ u"lng_mg_chat_lock_confirm"_q, u"Kirish kodini tasdiqlang"_q },
		{ u"lng_mg_chat_lock_set"_q, u"Kirish kodini oʻrnatish"_q },
		{ u"lng_mg_chat_lock_open"_q, u"Ochish"_q },
		{ u"lng_mg_chat_lock_how"_q, u"Bu chatni qanday qulflaysiz?"_q },
		{ u"lng_mg_chat_lock_common"_q, u"Umumiy parol"_q },
		{ u"lng_mg_chat_lock_separate"_q, u"Alohida parol"_q },
		{ u"lng_mg_chat_lock_continue"_q, u"Davom etish"_q },
		{ u"lng_mg_reminder_title"_q, u"Eslatmalar"_q },
		{ u"lng_mg_reminder"_q, u"Oʻqilmagan xabar eslatmasi"_q },
		{ u"lng_mg_reminder_delay"_q, u"Eslatma kechikishi (daqiqa)"_q },
		{ u"lng_mg_reminder_delay_ph"_q, u"Daqiqa (1–59)"_q },
		{ u"lng_mg_reminder_sound"_q, u"Eslatma ovozi"_q },
		{ u"lng_mg_reminder_sound_notification"_q, u"Bildirishnoma ovozi"_q },
		{ u"lng_mg_reminder_sound_alarm"_q, u"Budilnik ovozi"_q },
		{ u"lng_mg_reminder_sound_ringtone"_q, u"Qoʻngʻiroq ovozi"_q },
		{ u"lng_mg_reminder_sound_signal"_q, u"Signal ovozi"_q },
		{ u"lng_mg_chat_lock_section"_q, u"Chat qulfi"_q },
		{ u"lng_mg_chat_lock_change_common"_q, u"Umumiy parolni oʻzgartirish"_q },
		{ u"lng_mg_chat_lock_changed"_q, u"Umumiy parol oʻzgartirildi"_q },
		{ u"lng_mg_chat_lock_change_own"_q, u"Chat parolini oʻzgartirish"_q },
		{ u"lng_mg_chat_lock_own_changed"_q, u"Chat paroli oʻzgartirildi"_q },
		{ u"lng_mg_ocr_scan"_q, u"Matnni skanerlash"_q },
		{ u"lng_mg_ocr_title"_q, u"Matnni skanerlash"_q },
		{ u"lng_mg_ocr_recognizing"_q, u"Tanilmoqda…"_q },
		{ u"lng_mg_ocr_empty"_q, u"Matn topilmadi"_q },
		{ u"lng_mg_ocr_copy"_q, u"Nusxa olish"_q },
		{ u"lng_mg_ocr_copied"_q, u"Matn nusxalandi"_q },
		{ u"lng_mg_avatar_profile"_q, u"Avatar profilni ochadi"_q },
		{ u"lng_mg_show_seconds"_q, u"Soniyalarni koʻrsatish"_q },
		{ u"lng_mg_avatar_profile_about"_q, u"Chatlar roʻyxatida avatarni bossangiz, chat emas, profil ochiladi. Koʻrilmagan hikoyalar boʻlsa, avval oʻshalar ochiladi."_q },
	};
	return data;
}

const Table &Russian() {
	static const auto data = Table{
		{ u"lng_mg_deleted_tint"_q, u"Выделять удалённые сообщения цветом"_q },
		{ u"lng_mg_section_support"_q, u"Поддержка"_q },
		{ u"lng_mg_support_report"_q, u"Сообщить об ошибке в поддержку"_q },
		{ u"lng_mg_support_about"_q, u"Откроется группа помощи MilliyGram. Опишите, что произошло, и по возможности приложите скриншот."_q },
		{ u"lng_mg_features"_q, u"Возможности MilliyGram"_q },
		{ u"lng_mg_section_messages"_q, u"Сообщения"_q },
		{ u"lng_mg_save_deleted_msg"_q, u"Сохранять удалённые сообщения"_q },
		{ u"lng_mg_deleted_by_other"_q, u"удаленный"_q },
		{ u"lng_mg_deleted_by_me"_q, u"Удалено мной"_q },
		{ u"lng_mg_deleted_by_channel"_q, u"Удалено каналом"_q },
		{ u"lng_mg_save_edit_history"_q, u"Сохранять историю изменений"_q },
		{ u"lng_mg_saved_history_clear"_q, u"Очистить сохранённую историю"_q },
		{ u"lng_mg_saved_history_clear_sure"_q, u"Забыть удалённые сообщения и историю изменений, сохранённые на этом устройстве для этого аккаунта?\n\nЭто действие нельзя отменить."_q },
		{ u"lng_mg_saved_history_cleared"_q, u"Сохранённая история очищена."_q },
		{ u"lng_mg_deleted_messages"_q, u"Удалённые сообщения"_q },
		{ u"lng_mg_deleted_messages_empty"_q, u"Удалённых сообщений пока нет"_q },
		{ u"lng_mg_deleted_messages_empty_about"_q, u"Пока включено «Сохранять удалённые сообщения», здесь появляются сообщения, удалённые другими в этом чате."_q },
		{ u"lng_mg_deleted_messages_clear"_q, u"Очистить всё"_q },
		{ u"lng_mg_deleted_messages_clear_sure"_q, u"Сохранённые удалённые сообщения этого чата будут удалены с этого устройства.\n\nЭто действие нельзя отменить."_q },
		{ u"lng_mg_deleted_messages_forget"_q, u"Удалить навсегда"_q },
		{ u"lng_mg_deleted_messages_forget_sure"_q, u"Удалить это сообщение из чата и сохранённой истории навсегда?"_q },
		{ u"lng_mg_edit_history"_q, u"История изменений"_q },
		{ u"lng_mg_edit_history_empty"_q, u"Истории изменений пока нет"_q },
		{ u"lng_mg_edit_history_empty_about"_q, u"Сохраняются только правки, сделанные после включения функции."_q },
		{ u"lng_mg_save_story"_q, u"Сохранить историю"_q },
		{ u"lng_mg_section_data"_q, u"Данные"_q },
		{ u"lng_mg_stop_auto_download"_q, u"Остановить автозагрузку"_q },
		{ u"lng_mg_chat_preview"_q, u"Просмотр (без прочтения)"_q },
		{ u"lng_mg_section_interface"_q, u"Интерфейс"_q },
		{ u"lng_mg_hide_folder_tabs"_q, u"Скрыть вкладки папок"_q },
		{ u"lng_mg_section_stories"_q, u"Истории"_q },
		{ u"lng_mg_hide_stories"_q, u"Скрыть истории"_q },
		{ u"lng_mg_story_ghost"_q, u"Анонимный просмотр историй"_q },
		{ u"lng_mg_story_ghost_about"_q, u"Когда включено, авторы историй не увидят, что вы их посмотрели. В режиме призрака это уже включено."_q },
		{ u"lng_mg_section_confirm"_q, u"Подтверждение перед отправкой"_q },
		{ u"lng_mg_confirm_voice_toggle"_q, u"Подтверждать голосовые сообщения"_q },
		{ u"lng_mg_confirm_sticker_toggle"_q, u"Подтверждать стикеры"_q },
		{ u"lng_mg_confirm_gif_toggle"_q, u"Подтверждать GIF"_q },
		{ u"lng_mg_confirm_voice"_q, u"Отправить это голосовое сообщение?"_q },
		{ u"lng_mg_confirm_sticker"_q, u"Отправить этот стикер?"_q },
		{ u"lng_mg_confirm_gif"_q, u"Отправить этот GIF?"_q },
		{ u"lng_mg_one_time_voice"_q, u"Одноразовые голос и видео"_q },
		{ u"lng_mg_one_time_voice_on"_q, u"Одноразовые голос и видео: вкл ✓"_q },
		{ u"lng_mg_auto_answer_title"_q, u"Автоответ"_q },
		{ u"lng_mg_auto_answer"_q, u"Автоответ на входящие чаты"_q },
		{ u"lng_mg_auto_answer_text"_q, u"Текст автоответа"_q },
		{ u"lng_mg_auto_answer_placeholder"_q, u"Ответ, автоматически отправляемый в новые чаты"_q },
		{ u"lng_mg_join_requests"_q, u"Заявки на вступление"_q },
		{ u"lng_mg_join_requests_count#one"_q, u"{count} человек ждёт вступления."_q },
		{ u"lng_mg_join_requests_count#few"_q, u"{count} человека ждут вступления."_q },
		{ u"lng_mg_join_requests_count#many"_q, u"{count} человек ждут вступления."_q },
		{ u"lng_mg_join_requests_count#other"_q, u"{count} человека ждут вступления."_q },
		{ u"lng_mg_join_requests_none"_q, u"Нет ожидающих заявок."_q },
		{ u"lng_mg_join_requests_approve"_q, u"Принять все"_q },
		{ u"lng_mg_join_requests_decline"_q, u"Отклонить все"_q },
		{ u"lng_mg_join_requests_approved"_q, u"Заявки приняты."_q },
		{ u"lng_mg_join_requests_declined"_q, u"Заявки отклонены."_q },
		{ u"lng_mg_join_requests_error"_q, u"Что-то пошло не так."_q },
		{ u"lng_mg_section_channels"_q, u"Каналы"_q },
		{ u"lng_mg_auto_accept_join"_q, u"Автоприём заявок на вступление"_q },
		{ u"lng_mg_auto_accept_join_about"_q, u"Автоматически одобряет заявки на вступление в каналах и группах, куда вы можете добавлять участников."_q },
		{ u"lng_mg_join_all_accounts"_q, u"Вступить со всеми аккаунтами"_q },
		{ u"lng_mg_join_all_progress"_q, u"Вступление со всеми аккаунтами…"_q },
		{ u"lng_mg_join_all_none"_q, u"Нет других аккаунтов для вступления."_q },
		{ u"lng_mg_join_all_done#one"_q, u"Вступил {count} аккаунт."_q },
		{ u"lng_mg_join_all_done#few"_q, u"Вступили {count} аккаунта."_q },
		{ u"lng_mg_join_all_done#many"_q, u"Вступили {count} аккаунтов."_q },
		{ u"lng_mg_join_all_done#other"_q, u"Вступили {count} аккаунта."_q },
		{ u"lng_mg_hidden_accounts"_q, u"Скрытые аккаунты"_q },
		{ u"lng_mg_hidden_settings"_q, u"Настройки скрытых аккаунтов"_q },
		{ u"lng_mg_hidden_about_off"_q, u"Скрывайте аккаунты из списка. Открыть их можно только вашим кодом."_q },
		{ u"lng_mg_hidden_create_about"_q, u"Придумайте код. Им вы будете открывать скрытые аккаунты."_q },
		{ u"lng_mg_hidden_about_on"_q, u"Чтобы открыть их, нажмите и удерживайте кнопку добавления аккаунта в главном меню."_q },
		{ u"lng_mg_hidden_enter_code"_q, u"Введите код"_q },
		{ u"lng_mg_hidden_repeat_code"_q, u"Повторите код"_q },
		{ u"lng_mg_hidden_forgot"_q, u"Забыли код? Выйдите из этого аккаунта с другого устройства и войдите снова."_q },
		{ u"lng_mg_hidden_change_code"_q, u"Изменить код"_q },
		{ u"lng_mg_hidden_code_changed"_q, u"Код изменён"_q },
		{ u"lng_mg_hidden_hide_on_leave"_q, u"Скрывать при выходе из приложения"_q },
		{ u"lng_mg_hidden_hide_on_leave_about"_q, u"Если включено, скрытые аккаунты закрываются сразу, как только вы выходите из MilliyGram, а также при блокировке компьютера или MilliyGram. Если выключено, они остаются открытыми, даже после перезапуска, пока вы не закроете их в списке скрытых аккаунтов."_q },
		{ u"lng_mg_hidden_turn_off"_q, u"Отключить скрытые аккаунты"_q },
		{ u"lng_mg_hidden_turn_off_about"_q, u"Все скрытые аккаунты снова станут видимыми, а код будет удалён."_q },
		{ u"lng_mg_hidden_turn_off_button"_q, u"Отключить"_q },
		{ u"lng_mg_hidden_hide"_q, u"Скрыть аккаунт"_q },
		{ u"lng_mg_hidden_show"_q, u"Показать аккаунт"_q },
		{ u"lng_mg_hidden_hidden_toast"_q, u"Аккаунт скрыт"_q },
		{ u"lng_mg_hidden_shown_toast"_q, u"Аккаунт снова виден"_q },
		{ u"lng_mg_hidden_keep_one"_q, u"Хотя бы один аккаунт должен оставаться видимым."_q },
		{ u"lng_mg_hidden_empty"_q, u"Скрытых аккаунтов пока нет"_q },
		{ u"lng_mg_hidden_list_about"_q, u"Нажмите: открыть аккаунт. Правая кнопка мыши: вернуть в список."_q },
		{ u"lng_mg_hidden_lock"_q, u"Закрыть скрытые аккаунты"_q },
		{ u"lng_mg_chat_lock"_q, u"Заблокировать чат"_q },
		{ u"lng_mg_chat_unlock"_q, u"Разблокировать чат"_q },
		{ u"lng_mg_chat_locked"_q, u"Чат заблокирован"_q },
		{ u"lng_mg_chat_unlocked"_q, u"Чат разблокирован"_q },
		{ u"lng_mg_chat_lock_title"_q, u"Заблокированный чат"_q },
		{ u"lng_mg_chat_lock_enter"_q, u"Пароль"_q },
		{ u"lng_mg_chat_lock_confirm"_q, u"Подтвердите пароль"_q },
		{ u"lng_mg_chat_lock_set"_q, u"Установить пароль"_q },
		{ u"lng_mg_chat_lock_open"_q, u"Открыть"_q },
		{ u"lng_mg_chat_lock_how"_q, u"Как заблокировать этот чат?"_q },
		{ u"lng_mg_chat_lock_common"_q, u"Общий пароль"_q },
		{ u"lng_mg_chat_lock_separate"_q, u"Отдельный пароль"_q },
		{ u"lng_mg_chat_lock_continue"_q, u"Продолжить"_q },
		{ u"lng_mg_reminder_title"_q, u"Напоминания"_q },
		{ u"lng_mg_reminder"_q, u"Напоминание о непрочитанном"_q },
		{ u"lng_mg_reminder_delay"_q, u"Задержка напоминания (минуты)"_q },
		{ u"lng_mg_reminder_delay_ph"_q, u"Минуты (1–59)"_q },
		{ u"lng_mg_reminder_sound"_q, u"Звук напоминания"_q },
		{ u"lng_mg_reminder_sound_notification"_q, u"Звук уведомления"_q },
		{ u"lng_mg_reminder_sound_alarm"_q, u"Звук будильника"_q },
		{ u"lng_mg_reminder_sound_ringtone"_q, u"Звук звонка"_q },
		{ u"lng_mg_reminder_sound_signal"_q, u"Звуковой сигнал"_q },
		{ u"lng_mg_chat_lock_section"_q, u"Блокировка чата"_q },
		{ u"lng_mg_chat_lock_change_common"_q, u"Изменить общий пароль"_q },
		{ u"lng_mg_chat_lock_changed"_q, u"Общий пароль изменён"_q },
		{ u"lng_mg_chat_lock_change_own"_q, u"Изменить пароль чата"_q },
		{ u"lng_mg_chat_lock_own_changed"_q, u"Пароль чата изменён"_q },
		{ u"lng_mg_ocr_scan"_q, u"Распознать текст"_q },
		{ u"lng_mg_ocr_title"_q, u"Распознать текст"_q },
		{ u"lng_mg_ocr_recognizing"_q, u"Распознавание…"_q },
		{ u"lng_mg_ocr_empty"_q, u"Текст не найден"_q },
		{ u"lng_mg_ocr_copy"_q, u"Копировать"_q },
		{ u"lng_mg_ocr_copied"_q, u"Текст скопирован"_q },
		{ u"lng_mg_avatar_profile"_q, u"Аватар открывает профиль"_q },
		{ u"lng_mg_show_seconds"_q, u"Показывать секунды"_q },
		{ u"lng_mg_avatar_profile_about"_q, u"В списке чатов нажатие на аватар открывает профиль вместо чата. Непросмотренные истории по-прежнему открываются первыми."_q },
	};
	return data;
}

[[nodiscard]] std::vector<const Table*> TablesForCurrentLanguage() {
	const auto id = Lang::GetInstance().id();
	const auto code = id.split('-').front();
	if (code == u"uz"_q) {
		return { &Uzbek() };
	} else if (code == u"ru"_q) {
		return { &Russian() };
	}
	return {};
}

void Apply() {
	const auto tables = TablesForCurrentLanguage();
	if (tables.empty()) {
		// Other languages keep the compiled-in English base.
		return;
	}
	auto &instance = Lang::GetInstance();

	auto strings = QVector<MTPLangPackString>();
	for (const auto table : tables) {
		for (const auto &[key, value] : *table) {
			strings.push_back(MTP_langPackString(MTP_string(key), MTP_string(value)));
		}
	}

	// Build an incremental difference that only touches our own keys, so the
	// real Telegram strings (and any cloud updates) are left untouched. Keeping
	// from_version == to_version == current version satisfies applyDifference's
	// invariants without advancing the stored version number.
	const auto version = instance.version(Lang::Pack::Current);
	const auto difference = MTP_langPackDifference(
		MTP_string(Lang::LanguageIdOrDefault(instance.id())),
		MTP_int(version),
		MTP_int(version),
		MTP_vector<MTPLangPackString>(strings));
	instance.applyDifference(
		Lang::Pack::Current,
		difference.c_langPackDifference());
}

} // namespace

void SetupLang() {
	static auto lifetime = rpl::lifetime();
	static auto applying = false;

	const auto apply = [] {
		if (applying) {
			return;
		}
		applying = true;
		Apply();
		applying = false;
	};
	apply();

	// Re-inject whenever the user switches language (idChanges fires after the
	// instance has reset its values to the English base) and after every cloud
	// update, which may overwrite keys we translate. Apply() fires updated()
	// itself, so the flag stops it from recursing.
	auto &instance = Lang::GetInstance();
	rpl::merge(
		instance.idChanges() | rpl::to_empty,
		instance.updated()
	) | rpl::on_next(apply, lifetime);
}

QString UzbekLanguageId() {
	return u"uz-beta"_q;
}

bool IsUzbekLanguage(const QString &id) {
	return (id.split('-').front() == u"uz"_q);
}

} // namespace Mg
