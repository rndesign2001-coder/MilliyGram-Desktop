/*
This file is part of MilliyGram Desktop,
an unofficial Telegram client based on Telegram Desktop.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#pragma once

#include <rpl/producer.h>

#include <QtCore/QString>

namespace Mg {

// MilliyGram's own texts are written in Uzbek right in the code. This gives
// the text in the current interface language: Uzbek as is, Russian for a
// Russian interface, English for any other one. An unknown text is returned
// unchanged.
[[nodiscard]] QString Tr(const char *uzbek);
[[nodiscard]] rpl::producer<QString> TrValue(const char *uzbek);

[[nodiscard]] bool IsUzbekInterface();

} // namespace Mg
