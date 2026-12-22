/*
This file is part of MilliyGram Desktop,
an unofficial Telegram client based on Telegram Desktop.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#include "milliygram/mg_text.h"

#include "lang/lang_instance.h"

#include <QtCore/QByteArray>
#include <QtCore/QHash>

namespace Mg {
namespace {

struct Text {
	const char *uzbek = nullptr;
	const char *russian = nullptr;
	const char *english = nullptr;
};

constexpr Text kTexts[] = {
	{
		"Mavzular",
		"Темы",
		"Themes",
	},
	{
		"Tayyor mavzuni tanlang. Yangi mavzuni o'zingiz yaratish uchun pastdagi tugmani bosing.",
		"Выберите готовую тему. Чтобы создать свою, нажмите кнопку ниже.",
		"Choose a ready theme. To create your own, press the button below.",
	},
	{
		"Suzuvchi yumaloq panellar",
		"Плавающие скруглённые панели",
		"Floating rounded panels",
	},
	{
		"Jildlar tepada (tab ko'rinishida)",
		"Папки сверху (вкладками)",
		"Folders on top (as tabs)",
	},
	{
		"Mavzu yaratish",
		"Создать тему",
		"Create theme",
	},
	{
		"Yopish",
		"Закрыть",
		"Close",
	},
	{
		"Tun: binafsha",
		"Ночь: фиолетовая",
		"Night: violet",
	},
	{
		"Tungi mavzu",
		"Ночная тема",
		"Night theme",
	},
	{
		"Telegram klassik (tungi)",
		"Классическая Telegram (ночная)",
		"Telegram classic (night)",
	},
	{
		"Asl Telegram Desktop mavzusi",
		"Оригинальная тема Telegram Desktop",
		"The original Telegram Desktop theme",
	},
	{
		"Tun: Samarqand firuzasi",
		"Ночь: самаркандская бирюза",
		"Night: Samarkand turquoise",
	},
	{
		"Tun: atlas pushtisi",
		"Ночь: атласный розовый",
		"Night: atlas pink",
	},
	{
		"Tun: bayroq ko'ki",
		"Ночь: синий флага",
		"Night: flag blue",
	},
	{
		"Tun: oltin",
		"Ночь: золотая",
		"Night: gold",
	},
	{
		"Kunduz: moviy",
		"День: голубая",
		"Day: blue",
	},
	{
		"Kunduzgi mavzu",
		"Дневная тема",
		"Day theme",
	},
	{
		"Kunduz: yashil",
		"День: зелёная",
		"Day: green",
	},
	{
		"A'zolar",
		"Участники",
		"Members",
	},
	{
		"Chiqarilmoqda",
		"Удаление",
		"Removing",
	},
	{
		"Cheklanmoqda",
		"Ограничение",
		"Restricting",
	},
	{
		"Yuklanmoqda: ",
		"Загрузка: ",
		"Loading: ",
	},
	{
		" · belgilangan: ",
		" · выбрано: ",
		" · selected: ",
	},
	{
		"Ro'yxatni olib bo'lmadi: ",
		"Не удалось получить список: ",
		"Could not get the list: ",
	},
	{
		"qo'shilgan: ",
		"вступил(а): ",
		"joined: ",
	},
	{
		"o'chirilgan hisob · ",
		"удалённый аккаунт · ",
		"deleted account · ",
	},
	{
		"bot · ",
		"бот · ",
		"bot · ",
	},
	{
		"Profilni ochish",
		"Открыть профиль",
		"Open profile",
	},
	{
		"Belgilashni olib tashlash",
		"Снять выделение",
		"Deselect",
	},
	{
		"Belgilash",
		"Выбрать",
		"Select",
	},
	{
		" ta belgilandi",
		" выбрано",
		" selected",
	},
	{
		": yuklangan ro'yxatda topilmadi",
		": в загруженном списке не найдено",
		": not found in the loaded list",
	},
	{
		"Hammasini belgilash",
		"Выбрать всех",
		"Select all",
	},
	{
		"Belgilashni bekor qilish",
		"Отменить выделение",
		"Clear selection",
	},
	{
		"O'chirilgan hisoblar",
		"Удалённые аккаунты",
		"Deleted accounts",
	},
	{
		"Botlar",
		"Боты",
		"Bots",
	},
	{
		"Rasmsiz va username'siz",
		"Без фото и без username",
		"No photo and no username",
	},
	{
		"Oxirgi 1 soatda qo'shilganlar",
		"Вступившие за последний час",
		"Joined in the last hour",
	},
	{
		"Oxirgi 1 soat",
		"Последний час",
		"Last hour",
	},
	{
		"Oxirgi 24 soatda qo'shilganlar",
		"Вступившие за последние 24 часа",
		"Joined in the last 24 hours",
	},
	{
		"Oxirgi 24 soat",
		"Последние 24 часа",
		"Last 24 hours",
	},
	{
		"Oxirgi 7 kunda qo'shilganlar",
		"Вступившие за последние 7 дней",
		"Joined in the last 7 days",
	},
	{
		"Oxirgi 7 kun",
		"Последние 7 дней",
		"Last 7 days",
	},
	{
		"Ro'yxatni eksport qilish (CSV)",
		"Экспорт списка (CSV)",
		"Export the list (CSV)",
	},
	{
		"Qayta yuklash",
		"Обновить",
		"Reload",
	},
	{
		"Boshqa guruh yoki kanalga qo'shish",
		"Добавить в другую группу или канал",
		"Add to another group or channel",
	},
	{
		"Yozishni cheklash: 1 soat",
		"Запретить писать: 1 час",
		"Restrict writing: 1 hour",
	},
	{
		"1 soat",
		"1 час",
		"1 hour",
	},
	{
		"Yozishni cheklash: 1 kun",
		"Запретить писать: 1 день",
		"Restrict writing: 1 day",
	},
	{
		"1 kun",
		"1 день",
		"1 day",
	},
	{
		"Yozishni cheklash: 1 hafta",
		"Запретить писать: 1 неделя",
		"Restrict writing: 1 week",
	},
	{
		"1 hafta",
		"1 неделя",
		"1 week",
	},
	{
		"Yozishni cheklash: doimiy",
		"Запретить писать: навсегда",
		"Restrict writing: forever",
	},
	{
		"doimiy",
		"навсегда",
		"forever",
	},
	{
		"Belgilanganlarni eksport qilish (CSV)",
		"Экспорт выбранных (CSV)",
		"Export selected (CSV)",
	},
	{
		" ta a'zo chiqarib yuborilsinmi?\n\n",
		" участников удалить?\n\n",
		" members will be removed. Continue?\n\n",
	},
	{
		"Chiqarilganlar \"Chetlatilganlar\" ro'yxatiga tushadi va havola orqali qayta kira olmaydi. Istasangiz, u yerdan blokdan chiqarishingiz mumkin.",
		"Удалённые попадут в список «Удалённые пользователи» и не смогут вернуться по ссылке. При желании их можно разблокировать там же.",
		"They go to the \"Removed users\" list and can't come back by a link. You can unblock them there.",
	},
	{
		"\n\nTelegram cheklovlari sababli jarayon bir necha daqiqa davom etishi mumkin. Uni istalgan payt to'xtatish mumkin.",
		"\n\nИз-за ограничений Telegram это может занять несколько минут. Процесс можно остановить в любой момент.",
		"\n\nBecause of Telegram limits this may take several minutes. You can stop it at any time.",
	},
	{
		"Chiqarish",
		"Удалить",
		"Remove",
	},
	{
		"Avval a'zolarni belgilang",
		"Сначала выберите участников",
		"Select members first",
	},
	{
		" ta a'zoga yozish taqiqlansinmi? Muddat: ",
		" участникам запретить писать? Срок: ",
		" members won't be able to write. Period: ",
	},
	{
		".\n\nUlar guruhni o'qiy oladi, lekin xabar, media va stiker yubora olmaydi.",
		".\n\nОни смогут читать группу, но не смогут отправлять сообщения, медиа и стикеры.",
		".\n\nThey can read the group, but can't send messages, media and stickers.",
	},
	{
		"Cheklash",
		"Ограничить",
		"Restrict",
	},
	{
		"yozishi cheklangan",
		"писать запрещено",
		"can't write",
	},
	{
		"Telegram cheklovi: ",
		"Ограничение Telegram: ",
		"Telegram limit: ",
	},
	{
		" soniya kutilmoqda…",
		" сек. ожидания…",
		" seconds to wait…",
	},
	{
		"Chiqarildi: ",
		"Удалено: ",
		"Removed: ",
	},
	{
		"Cheklandi: ",
		"Ограничено: ",
		"Restricted: ",
	},
	{
		", bo'lmadi: ",
		", не удалось: ",
		", failed: ",
	},
	{
		" (to'xtatildi)",
		" (остановлено)",
		" (stopped)",
	},
	{
		"Bu chatga a'zo qo'shish huquqingiz yo'q",
		"У вас нет права добавлять участников в этот чат",
		"You can't add members to this chat",
	},
	{
		"Ular allaqachon shu chatda",
		"Они уже в этом чате",
		"They are already in this chat",
	},
	{
		" ta a'zo \"",
		" участников добавляются в «",
		" members are being added to \"",
	},
	{
		"\" ga qo'shilmoqda",
		"»",
		"\"",
	},
	{
		"Qaysi chatga qo'shilsin?",
		"В какой чат добавить?",
		"Which chat to add to?",
	},
	{
		"№;ID;Ism;Familiya;Username;Telefon;Qo'shilgan;Bot;O'chirilgan hisob",
		"№;ID;Имя;Фамилия;Username;Телефон;Вступил;Бот;Удалённый аккаунт",
		"No;ID;First name;Last name;Username;Phone;Joined;Bot;Deleted account",
	},
	{
		"ha",
		"да",
		"yes",
	},
	{
		"Eksport qilinadigan a'zo yo'q",
		"Нет участников для экспорта",
		"No members to export",
	},
	{
		"Ro'yxatni saqlash",
		"Сохранить список",
		"Save the list",
	},
	{
		"Faylni yozib bo'lmadi",
		"Не удалось записать файл",
		"Could not write the file",
	},
	{
		" ta a'zo saqlandi",
		" участников сохранено",
		" members saved",
	},
	{
		"To'xtatish",
		"Остановить",
		"Stop",
	},
	{
		"Amallar",
		"Действия",
		"Actions",
	},
	{
		"Bekor qilish",
		"Отмена",
		"Cancel",
	},
	{
		"Tez belgilash",
		"Быстрый выбор",
		"Quick select",
	},
	{
		"Imzoni o'rnatish",
		"Задать подпись",
		"Set signature",
	},
	{
		"Masalan: @kanalim",
		"Например: @moykanal",
		"Example: @mychannel",
	},
	{
		"Saqlash",
		"Сохранить",
		"Save",
	},
	{
		"yo'q",
		"нет",
		"off",
	},
	{
		" daqiqa",
		" мин.",
		" min",
	},
	{
		" soat",
		" ч.",
		" h",
	},
	{
		" kun",
		" дн.",
		" d",
	},
	{
		"Avto-o'chirish: ",
		"Автоудаление: ",
		"Auto-delete: ",
	},
	{
		"Yuborish vaqti: ",
		"Время отправки: ",
		"Send time: ",
	},
	{
		"Yuborish vaqti: hozir",
		"Время отправки: сейчас",
		"Send time: now",
	},
	{
		"Maxsus uzatildi",
		"Переслано",
		"Forwarded",
	},
	{
		"Maxsus uzatish: chatni tanlang",
		"Особая пересылка: выберите чат",
		"Custom forward: choose a chat",
	},
	{
		"Maxsus uzatish",
		"Особая пересылка",
		"Custom forward",
	},
	{
		"1. Izohni tahrirlang",
		"1. Измените подпись",
		"1. Edit the caption",
	},
	{
		"Izoh / matn",
		"Подпись / текст",
		"Caption / text",
	},
	{
		"Qalin",
		"Жирный",
		"Bold",
	},
	{
		"Qiya",
		"Курсив",
		"Italic",
	},
	{
		"Tagi chizilgan",
		"Подчёркнутый",
		"Underline",
	},
	{
		"Ustidan chizilgan",
		"Зачёркнутый",
		"Strikethrough",
	},
	{
		"Kod",
		"Код",
		"Code",
	},
	{
		"Spoiler",
		"Спойлер",
		"Spoiler",
	},
	{
		"Iqtibos",
		"Цитата",
		"Quote",
	},
	{
		"Formatni tozalash",
		"Убрать формат",
		"Clear formatting",
	},
	{
		"Matnni belgilab formatni tanlang. Havola: matnni belgilab Ctrl+K.",
		"Выделите текст и выберите формат. Ссылка: выделите текст и нажмите Ctrl+K.",
		"Select text and choose a format. Link: select text and press Ctrl+K.",
	},
	{
		"2. Tezkor amallar",
		"2. Быстрые действия",
		"2. Quick actions",
	},
	{
		"Asl matn",
		"Исходный текст",
		"Original text",
	},
	{
		"Havolalarni o'chirish",
		"Удалить ссылки",
		"Remove links",
	},
	{
		"@ va linklarni tozalash",
		"Убрать @ и ссылки",
		"Remove @ and links",
	},
	{
		"Imzo qo'shish",
		"Добавить подпись",
		"Add signature",
	},
	{
		"3. Yuborish",
		"3. Отправка",
		"3. Sending",
	},
	{
		"Mediani ham yuborish",
		"Отправить и медиа",
		"Send media too",
	},
	{
		"Spoiler bilan yashirish",
		"Скрыть под спойлер",
		"Hide with a spoiler",
	},
	{
		"Ovozsiz yuborish",
		"Отправить без звука",
		"Send without sound",
	},
	{
		"Yuborish vaqti",
		"Время отправки",
		"Send time",
	},
	{
		"Hozir yuborish",
		"Отправить сейчас",
		"Send now",
	},
	{
		"Avto-o'chirish: yuborilgan post belgilangan vaqtdan keyin hamma uchun o'chiriladi (MilliyGram ochiq bo'lishi kerak, yopiq bo'lsa keyingi ochilishda). Vaqti belgilangan postlarga qo'llanmaydi.",
		"Автоудаление: отправленный пост удалится у всех через заданное время (MilliyGram должен быть открыт, иначе при следующем запуске). К отложенным постам не применяется.",
		"Auto-delete: the sent post is deleted for everyone after the chosen time (MilliyGram must be open, otherwise at the next start). Not applied to scheduled posts.",
	},
	{
		"Xabar sizning nomingizdan, \"Forwarded from\" belgisisiz yuboriladi. Pastdagi \"Chatni tanlash\" tugmasini bosing.",
		"Сообщение отправится от вашего имени, без пометки «Переслано от». Нажмите «Выбрать чат» внизу.",
		"The message is sent from you, without \"Forwarded from\". Press \"Choose chat\" below.",
	},
	{
		"Chatni tanlash",
		"Выбрать чат",
		"Choose chat",
	},
	{
		"Yuklanmalar",
		"Загрузки",
		"Downloads",
	},
	{
		" ta yuklanmoqda",
		" загружается",
		" downloading",
	},
	{
		"Sharpa rejimi",
		"Режим призрака",
		"Ghost mode",
	},
	{
		"A'zolarni boshqarish",
		"Управление участниками",
		"Manage members",
	},
	{
		"Hammasini to'xtatish",
		"Остановить все",
		"Stop all",
	},
	{
		"Yuklash papkasini ochish",
		"Открыть папку загрузок",
		"Open downloads folder",
	},
	{
		"Xotiradan foydalanish (kesh)",
		"Использование памяти (кэш)",
		"Storage usage (cache)",
	},
	{
		"Bot token bilan kirish",
		"Войти по токену бота",
		"Log in with a bot token",
	},
	{
		"@BotFather bergan tokenni kiriting (masalan, 123456:ABC-DEF...).",
		"Введите токен от @BotFather (например, 123456:ABC-DEF...).",
		"Enter the token from @BotFather (like 123456:ABC-DEF...).",
	},
	{
		"Bot token",
		"Токен бота",
		"Bot token",
	},
	{
		"Kirish",
		"Войти",
		"Log in",
	},
	{
		"Bot token noto'g'ri",
		"Неверный токен бота",
		"Wrong bot token",
	},
	{
		"MilliyGram — Telegram API asosida ishlaydigan mustaqil o'zbekcha messenjer.\nYangiliklar: @MilliyGramm · Chat: @MilliyGramChat",
		"MilliyGram — независимый узбекский мессенджер на основе Telegram API.\nНовости: @MilliyGramm · Чат: @MilliyGramChat",
		"MilliyGram is an independent Uzbek messenger based on the Telegram API.\nNews: @MilliyGramm · Chat: @MilliyGramChat",
	},
	{
		"Lotin ↔ kirill",
		"Латиница ↔ кириллица",
		"Latin ↔ Cyrillic",
	},
	{
		"Tezkor shablonlar",
		"Быстрые шаблоны",
		"Quick templates",
	},
	{
		"Yangi shablon",
		"Новый шаблон",
		"New template",
	},
	{
		"Shablonni tahrirlash",
		"Изменить шаблон",
		"Edit template",
	},
	{
		"Qaysi shablon?",
		"Какой шаблон?",
		"Which template?",
	},
	{
		"Tayyor",
		"Готово",
		"Done",
	},
	{
		"Tahrirlash",
		"Изменить",
		"Edit",
	},
	{
		"Masalan: manzil, karta raqami, \"hozir bandman\"",
		"Например: адрес, номер карты, «сейчас занят»",
		"Example: address, card number, \"busy now\"",
	},
	{
		"O'chirish",
		"Удалить",
		"Delete",
	},
	{
		"Hali shablon yo'q. Ko'p yoziladigan gaplarni qo'shing, keyin bir bosishda yozish maydoniga qo'yiladi.",
		"Шаблонов пока нет. Добавьте часто используемые фразы, и они будут вставляться в поле ввода одним нажатием.",
		"No templates yet. Add the phrases you often write, then one click puts them in the message field.",
	},
	{
		"+ Yangi",
		"+ Новый",
		"+ New",
	},
	{
		"Kirill yozuvi",
		"Кириллица",
		"Cyrillic",
	},
	{
		"Lotin yozuvi",
		"Латиница",
		"Latin",
	},
	{
		"Yangi lotin yozuvi (2026)",
		"Новая латиница (2026)",
		"New Latin (2026)",
	},
	{
		"Yozuvni o'girish",
		"Сменить алфавит",
		"Convert script",
	},
	{
		"Nusxa olish",
		"Копировать",
		"Copy",
	},
	{
		"Tugma matnini nusxalash",
		"Копировать текст кнопки",
		"Copy button text",
	},
	{
		"Yangi versiya chiqdi",
		"Вышла новая версия",
		"New version available",
	},
	{
		"Fayl brauzerda yuklanadi. MilliyGram'ni yopib, uni ishga tushiring: chatlar va sozlamalar joyida qoladi.",
		"Файл загрузится в браузере. Закройте MilliyGram и запустите его: чаты и настройки сохранятся.",
		"The file is downloaded in the browser. Close MilliyGram and run it: your chats and settings stay.",
	},
	{
		"Yuklab olish",
		"Скачать",
		"Download",
	},
	{
		"Keyinroq",
		"Позже",
		"Later",
	},
	{
		"Portativ (zip)",
		"Портативная (zip)",
		"Portable (zip)",
	},
	{
		"Tekshirib bo'lmadi. Internetni tekshirib, qayta urinib ko'ring.",
		"Не удалось проверить. Проверьте интернет и попробуйте снова.",
		"Could not check. Check your connection and try again.",
	},
	{
		"Sizda eng yangi versiya o'rnatilgan",
		"У вас установлена последняя версия",
		"You have the latest version",
	},
	{
		"Ko'p yoziladigan gaplarni saqlang va chatdagi ⋮ menyudan bir bosishda yozish maydoniga qo'ying.",
		"Сохраните часто используемые фразы и вставляйте их одним нажатием из меню ⋮ чата.",
		"Save the phrases you often write and insert them with one click from the ⋮ menu of a chat.",
	},
	{
		"Yangilanish",
		"Обновление",
		"Updates",
	},
	{
		"Yangi versiyani tekshirish",
		"Проверять новые версии",
		"Check for new versions",
	},
	{
		"Hozir tekshirish",
		"Проверить сейчас",
		"Check now",
	},
	{
		"MilliyGram GitHub sahifasidan yangi versiya bor-yo'qligini so'raydi. Shaxsiy ma'lumot yuborilmaydi.",
		"MilliyGram узнаёт о новой версии на своей странице GitHub. Личные данные не отправляются.",
		"MilliyGram asks its GitHub page if there is a new version. No personal data is sent.",
	},
};

[[nodiscard]] const Text *Find(const char *uzbek) {
	static const auto index = [] {
		auto result = QHash<QByteArray, const Text*>();
		for (const auto &text : kTexts) {
			result.insert(QByteArray(text.uzbek), &text);
		}
		return result;
	}();
	return index.value(QByteArray(uzbek), nullptr);
}

[[nodiscard]] QString InterfaceLanguage() {
	return Lang::GetInstance().id().split('-').front();
}

} // namespace

QString Tr(const char *uzbek) {
	const auto language = InterfaceLanguage();
	if (language != u"uz"_q) {
		if (const auto text = Find(uzbek)) {
			return QString::fromUtf8((language == u"ru"_q)
				? text->russian
				: text->english);
		}
	}
	return QString::fromUtf8(uzbek);
}

rpl::producer<QString> TrValue(const char *uzbek) {
	return rpl::single(Tr(uzbek));
}

bool IsUzbekInterface() {
	return (InterfaceLanguage() == u"uz"_q);
}

} // namespace Mg
