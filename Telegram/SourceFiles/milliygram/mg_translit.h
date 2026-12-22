/*
This file is part of MilliyGram Desktop,
an unofficial Telegram client based on Telegram Desktop.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#pragma once

#include <QtCore/QString>

namespace Mg {

// The three ways to write Uzbek.
enum class Script {
	Cyrillic,
	Latin, // 1995: oʻ, gʻ, sh, ch
	NewLatin, // 2026: ö, ğ, ş, ç
};

[[nodiscard]] Script DetectScript(const QString &text);

// Links, @usernames, #hashtags, /commands and emails are left as is.
[[nodiscard]] QString ConvertScript(const QString &text, Script to);

// Cyrillic to Latin, any Latin to Cyrillic.
[[nodiscard]] QString FlipScript(const QString &text);

// Letters that only Uzbek has among the languages usually seen in chats.
[[nodiscard]] bool LooksUzbek(const QString &text);

} // namespace Mg
