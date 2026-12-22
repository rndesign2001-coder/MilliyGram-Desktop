/*
This file is part of MilliyGram Desktop,
an unofficial Telegram client based on Telegram Desktop.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#pragma once

namespace Mg {

// Looks for a new release of MilliyGram Desktop on GitHub and offers to
// download it. Nothing is sent besides the request itself.
void SetupUpdateCheck();

// Asked by the user: says also that there is nothing new.
void CheckForUpdateNow();

[[nodiscard]] bool UpdateCheckEnabled();
void SetUpdateCheckEnabled(bool enabled);
[[nodiscard]] rpl::producer<bool> UpdateCheckEnabledValue();

} // namespace Mg
