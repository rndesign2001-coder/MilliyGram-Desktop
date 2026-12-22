/*
This file is part of MilliyGram Desktop,
an unofficial Telegram client based on Telegram Desktop.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#pragma once

#include <QtCore/QStringList>

namespace MilliyGram {

inline constexpr auto kVersion = "2.2.0";

// Sharpa rejimi: o'qilganlik, "yozmoqda…", onlayn holat va hikoya ko'rishlari serverga yuborilmaydi.
[[nodiscard]] bool GhostEnabled();
void SetGhostEnabled(bool enabled);
[[nodiscard]] rpl::producer<bool> GhostValue();

// Suzuvchi yumaloq panellar (chatlar ro'yxati, chat va ma'lumot paneli orasida bo'shliq).
[[nodiscard]] bool FloatingPanels();
void SetFloatingPanels(bool enabled);
[[nodiscard]] rpl::producer<bool> FloatingPanelsValue();

// Maxsus uzatishdagi "Imzo" (izoh oxiriga qo'shiladigan matn).
[[nodiscard]] QString ForwardSignature();
void SetForwardSignature(const QString &signature);

// Tezkor shablonlar: ko'p yoziladigan matnlar.
[[nodiscard]] QStringList Templates();
void SetTemplates(const QStringList &list);

// Yangi versiyani tekshirish va oxirgi marta taklif qilingan versiya.
[[nodiscard]] bool UpdateCheck();
void SetUpdateCheck(bool enabled);
[[nodiscard]] rpl::producer<bool> UpdateCheckValue();
[[nodiscard]] QString OfferedUpdate();
void SetOfferedUpdate(const QString &version);

} // namespace MilliyGram
