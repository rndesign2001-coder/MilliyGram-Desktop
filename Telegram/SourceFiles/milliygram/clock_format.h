/*
This file is part of MilliyGram Desktop,
an unofficial Telegram client based on Telegram Desktop.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
/*
Clock text with optional seconds. Telegram Desktop formats times through
Ui::FormatDialogsDate and QLocale in the lower td_ui layer, which cannot reach
MilliyGram settings, so the app-layer call sites go through these helpers instead.
Equivalent of the Android TimeWithSeconds hook.
*/
#pragma once

#include <QtCore/QDateTime>
#include <QtCore/QString>

namespace Mg {

// Locale short time, with ":ss" added when "Show seconds" is on.
[[nodiscard]] QString ClockText(QTime time);

// Ui::FormatDialogsDate with the same rules, seconds included when on.
[[nodiscard]] QString DialogsDateText(const QDateTime &lastTime);

// Changes when the setting flips, so cached texts can be invalidated.
[[nodiscard]] int ClockSerial();

} // namespace Mg
