/*
This file is part of MilliyGram Desktop,
an unofficial Telegram client based on Telegram Desktop.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#include "milliygram/mg_translit.h"

namespace Mg {
namespace {

[[nodiscard]] bool IsApostrophe(QChar ch) {
	switch (ch.unicode()) {
	case 0x0027:
	case 0x0060:
	case 0x02BB:
	case 0x02BC:
	case 0x2018:
	case 0x2019: return true;
	}
	return false;
}

[[nodiscard]] bool IsNewLetter(QChar ch) {
	switch (ch.toLower().unicode()) {
	case u'ş':
	case u'ç':
	case u'ğ':
	case u'ö': return true;
	}
	return false;
}

[[nodiscard]] QChar At(const QString &text, int index) {
	return (index >= 0 && index < text.size()) ? text[index] : QChar(u' ');
}

[[nodiscard]] bool IsCyrillicVowel(QChar ch) {
	return QStringView(u"аеёиоуэюяўы").contains(ch.toLower());
}

[[nodiscard]] bool IsLatinVowel(QChar ch) {
	return QStringView(u"aeiouö").contains(ch.toLower());
}

// "Ш" gives "Sh" in "Шаҳар" and "SH" in "ШАҲАР".
[[nodiscard]] QString Cased(const QString &value, const QString &from, int i) {
	if (!from[i].isUpper()) {
		return value;
	}
	const auto next = At(from, i + 1);
	const auto allUpper = next.isUpper()
		|| (!next.isLetter() && At(from, i - 1).isUpper());
	return (value.size() == 1 || allUpper)
		? value.toUpper()
		: (value[0].toUpper() + value.mid(1));
}

[[nodiscard]] QString ToLatin(const QString &text, bool fresh) {
	auto result = QString();
	result.reserve(text.size() + 16);
	for (auto i = 0, count = int(text.size()); i != count; ++i) {
		const auto ch = text[i];
		const auto prev = At(text, i - 1);
		auto value = QString();
		auto apostrophe = false;
		switch (ch.toLower().unicode()) {
		case u'а': value = u"a"_q; break;
		case u'б': value = u"b"_q; break;
		case u'в': value = u"v"_q; break;
		case u'г': value = u"g"_q; break;
		case u'д': value = u"d"_q; break;
		case u'е': {
			const auto sign = prev.toLower();
			value = (!prev.isLetter()
				|| IsCyrillicVowel(prev)
				|| sign == QChar(u'ъ')
				|| sign == QChar(u'ь'))
				? u"ye"_q
				: u"e"_q;
		} break;
		case u'ё': value = u"yo"_q; break;
		case u'ж': value = u"j"_q; break;
		case u'з': value = u"z"_q; break;
		case u'и': value = u"i"_q; break;
		case u'й': value = u"y"_q; break;
		case u'к': value = u"k"_q; break;
		case u'л': value = u"l"_q; break;
		case u'м': value = u"m"_q; break;
		case u'н': value = u"n"_q; break;
		case u'о': value = u"o"_q; break;
		case u'п': value = u"p"_q; break;
		case u'р': value = u"r"_q; break;
		case u'с': value = u"s"_q; break;
		case u'т': value = u"t"_q; break;
		case u'у': value = u"u"_q; break;
		case u'ф': value = u"f"_q; break;
		case u'х': value = u"x"_q; break;
		case u'ц':
			value = (prev.isLetter() && IsCyrillicVowel(prev))
				? u"ts"_q
				: u"s"_q;
			break;
		case u'ч': value = fresh ? u"ç"_q : u"ch"_q; break;
		case u'ш':
		case u'щ': value = fresh ? u"ş"_q : u"sh"_q; break;
		case u'ъ': value = u"ʼ"_q; break;
		case u'ы': value = u"i"_q; break;
		case u'ь': continue;
		case u'э': value = u"e"_q; break;
		case u'ю': value = u"yu"_q; break;
		case u'я': value = u"ya"_q; break;
		case u'ў':
			value = fresh ? u"ö"_q : u"o"_q;
			apostrophe = !fresh;
			break;
		case u'қ': value = u"q"_q; break;
		case u'ғ':
			value = fresh ? u"ğ"_q : u"g"_q;
			apostrophe = !fresh;
			break;
		case u'ҳ': value = u"h"_q; break;
		default: result.append(ch); continue;
		}
		result.append(Cased(value, text, i));
		if (apostrophe) {
			result.append(QChar(0x02BB));
		}
	}
	return result;
}

[[nodiscard]] QString ToCyrillic(const QString &text, bool fresh) {
	auto result = QString();
	result.reserve(text.size());
	for (auto i = 0, count = int(text.size()); i < count; ++i) {
		const auto ch = text[i];
		const auto low = ch.toLower();
		const auto next = At(text, i + 1).toLower();
		auto value = QChar();
		auto skip = 0;
		if (low == QChar(u'ş')) {
			value = u'ш';
		} else if (low == QChar(u'ç')) {
			value = u'ч';
		} else if (low == QChar(u'ö')) {
			value = u'ў';
		} else if (low == QChar(u'ğ')) {
			value = u'ғ';
		} else if (!fresh
			&& (low == QChar(u'o') || low == QChar(u'g'))
			&& IsApostrophe(next)) {
			value = (low == QChar(u'o')) ? u'ў' : u'ғ';
			skip = 1;
		} else if (!fresh && low == QChar(u's') && next == QChar(u'h')) {
			value = u'ш';
			skip = 1;
		} else if (low == QChar(u'c') && next == QChar(u'h')) {
			value = u'ч';
			skip = 1;
		} else if (low == QChar(u'y')
			&& (next == QChar(u'u')
				|| next == QChar(u'a')
				|| next == QChar(u'e')
				|| (next == QChar(u'o')
					&& !IsApostrophe(At(text, i + 2))))) {
			value = (next == QChar(u'u'))
				? u'ю'
				: (next == QChar(u'a'))
				? u'я'
				: (next == QChar(u'e'))
				? u'е'
				: u'ё';
			skip = 1;
		} else {
			const auto prev = At(text, i - 1);
			switch (low.unicode()) {
			case u'a': value = u'а'; break;
			case u'b': value = u'б'; break;
			case u'c': value = u'с'; break;
			case u'd': value = u'д'; break;
			case u'e':
				value = (!prev.isLetter() || IsLatinVowel(prev))
					? u'э'
					: u'е';
				break;
			case u'f': value = u'ф'; break;
			case u'g': value = u'г'; break;
			case u'h': value = u'ҳ'; break;
			case u'i': value = u'и'; break;
			case u'j': value = u'ж'; break;
			case u'k': value = u'к'; break;
			case u'l': value = u'л'; break;
			case u'm': value = u'м'; break;
			case u'n': value = u'н'; break;
			case u'o': value = u'о'; break;
			case u'p': value = u'п'; break;
			case u'q': value = u'қ'; break;
			case u'r': value = u'р'; break;
			case u's': value = u'с'; break;
			case u't': value = u'т'; break;
			case u'u': value = u'у'; break;
			case u'v':
			case u'w': value = u'в'; break;
			case u'x': value = u'х'; break;
			case u'y': value = u'й'; break;
			case u'z': value = u'з'; break;
			default:
				if (IsApostrophe(ch)
					&& prev.isLetter()
					&& next.isLetter()) {
					value = u'ъ';
				}
				break;
			}
		}
		if (value.isNull()) {
			result.append(ch);
		} else {
			result.append(ch.isUpper() ? value.toUpper() : value);
			i += skip;
		}
	}
	return result;
}

[[nodiscard]] QString OldToNew(const QString &text) {
	auto result = QString();
	result.reserve(text.size());
	for (auto i = 0, count = int(text.size()); i < count; ++i) {
		const auto ch = text[i];
		const auto low = ch.toLower();
		const auto next = At(text, i + 1);
		auto value = QChar();
		if ((low == QChar(u'o') || low == QChar(u'g'))
			&& IsApostrophe(next)
			&& (At(text, i - 1).isLetter() || At(text, i + 2).isLetter())) {
			value = (low == QChar(u'o')) ? u'ö' : u'ğ';
		} else if ((low == QChar(u's') || low == QChar(u'c'))
			&& next.toLower() == QChar(u'h')) {
			value = (low == QChar(u's')) ? u'ş' : u'ç';
		}
		if (value.isNull()) {
			result.append(ch);
		} else {
			result.append(ch.isUpper() ? value.toUpper() : value);
			++i;
		}
	}
	return result;
}

[[nodiscard]] QString NewToOld(const QString &text) {
	auto result = QString();
	result.reserve(text.size() + 8);
	for (auto i = 0, count = int(text.size()); i != count; ++i) {
		const auto ch = text[i];
		switch (ch.toLower().unicode()) {
		case u'ö':
			result.append(ch.isUpper() ? QChar(u'O') : QChar(u'o'));
			result.append(QChar(0x02BB));
			break;
		case u'ğ':
			result.append(ch.isUpper() ? QChar(u'G') : QChar(u'g'));
			result.append(QChar(0x02BB));
			break;
		case u'ş': result.append(Cased(u"sh"_q, text, i)); break;
		case u'ç': result.append(Cased(u"ch"_q, text, i)); break;
		default: result.append(ch); break;
		}
	}
	return result;
}

[[nodiscard]] QString ConvertPlain(
		const QString &text,
		Script from,
		Script to) {
	if (text.isEmpty() || from == to) {
		return text;
	} else if (from == Script::Cyrillic) {
		return ToLatin(text, to == Script::NewLatin);
	} else if (to == Script::Cyrillic) {
		return ToCyrillic(text, from == Script::NewLatin);
	}
	return (to == Script::NewLatin) ? OldToNew(text) : NewToOld(text);
}

// A link, a @username, a #hashtag, a /command or an email.
[[nodiscard]] bool IsProtected(QStringView word) {
	while (!word.isEmpty() && QStringView(u"([{\"«“'").contains(word[0])) {
		word = word.mid(1);
	}
	if (word.isEmpty()) {
		return false;
	} else if (QStringView(u"@#$/").contains(word[0])
		&& word.size() > 1
		&& (word[1].isLetterOrNumber() || word[1] == QChar(u'_'))) {
		return true;
	}
	const auto low = word.toString().toLower();
	if (low.contains(u"://"_q)
		|| low.startsWith(u"www."_q)
		|| low.startsWith(u"t.me/"_q)
		|| low.startsWith(u"tg:"_q)) {
		return true;
	}
	const auto at = low.indexOf(u'@');
	if (at > 0 && low.indexOf(u'.', at) > at + 1) {
		return true;
	}
	const auto dot = low.indexOf(u'.');
	return (dot > 0)
		&& (dot < low.size() - 2)
		&& (low.indexOf(u'/') > dot);
}

// Calls the callback with the ranges of the words that must not change.
template <typename Callback>
void EnumerateProtected(const QString &text, Callback &&callback) {
	const auto count = int(text.size());
	for (auto i = 0; i < count;) {
		if (text[i].isSpace()) {
			++i;
			continue;
		}
		auto till = i;
		while (till < count && !text[till].isSpace()) {
			++till;
		}
		if (IsProtected(QStringView(text).mid(i, till - i))) {
			callback(i, till);
		}
		i = till;
	}
}

} // namespace

Script DetectScript(const QString &full) {
	// Links are in Latin in any text.
	auto text = full;
	EnumerateProtected(full, [&](int from, int till) {
		for (auto i = from; i != till; ++i) {
			text[i] = QChar(u' ');
		}
	});
	auto cyrillic = 0;
	auto latin = 0;
	auto fresh = 0;
	auto old = 0;
	for (auto i = 0, count = int(text.size()); i != count; ++i) {
		const auto low = text[i].toLower();
		const auto code = low.unicode();
		if (code >= 0x0400 && code <= 0x04FF) {
			++cyrillic;
			continue;
		} else if (IsNewLetter(low)) {
			++latin;
			++fresh;
			continue;
		} else if (code < u'a' || code > u'z') {
			continue;
		}
		++latin;
		const auto next = At(text, i + 1);
		if ((code == u's' || code == u'c') && next.toLower() == QChar(u'h')) {
			++old;
		} else if ((code == u'o' || code == u'g')
			&& IsApostrophe(next)
			&& At(text, i + 2).isLetter()) {
			++old;
		}
	}
	return (cyrillic > latin)
		? Script::Cyrillic
		: (fresh > 0 && fresh >= old)
		? Script::NewLatin
		: Script::Latin;
}

QString ConvertScript(const QString &text, Script to) {
	const auto from = DetectScript(text);
	if (from == to) {
		return text;
	}
	auto result = QString();
	auto plainFrom = 0;
	EnumerateProtected(text, [&](int wordFrom, int wordTill) {
		result.append(ConvertPlain(
			text.mid(plainFrom, wordFrom - plainFrom),
			from,
			to));
		result.append(QStringView(text).mid(wordFrom, wordTill - wordFrom));
		plainFrom = wordTill;
	});
	result.append(ConvertPlain(text.mid(plainFrom), from, to));
	return result;
}

QString FlipScript(const QString &text) {
	return ConvertScript(text, (DetectScript(text) == Script::Cyrillic)
		? Script::Latin
		: Script::Cyrillic);
}

bool LooksUzbek(const QString &text) {
	for (auto i = 0, count = int(text.size()); i != count; ++i) {
		const auto low = text[i].toLower();
		if (QStringView(u"ўқғҳ").contains(low)
			|| ((low == QChar(u'o') || low == QChar(u'g'))
				&& IsApostrophe(At(text, i + 1))
				&& At(text, i + 2).isLetter())) {
			return true;
		}
	}
	return false;
}

} // namespace Mg
