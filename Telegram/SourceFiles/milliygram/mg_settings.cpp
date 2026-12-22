/*
This file is part of MilliyGram Desktop,
an unofficial Telegram client based on Telegram Desktop.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#include "milliygram/mg_settings.h"

#include "settings.h"

#include <QtCore/QSettings>

namespace MilliyGram {
namespace {

[[nodiscard]] QSettings &Storage() {
	static auto result = QSettings(
		cWorkingDir() + u"tdata/milliygram.ini"_q,
		QSettings::IniFormat);
	return result;
}

[[nodiscard]] rpl::variable<bool> &Ghost() {
	static auto result = rpl::variable<bool>(
		Storage().value(u"ghost/enabled"_q, false).toBool());
	return result;
}

[[nodiscard]] rpl::variable<bool> &Floating() {
	static auto result = rpl::variable<bool>(
		Storage().value(u"ui/floating_panels"_q, true).toBool());
	return result;
}

[[nodiscard]] rpl::variable<bool> &UpdateCheckVariable() {
	static auto result = rpl::variable<bool>(
		Storage().value(u"updates/check"_q, true).toBool());
	return result;
}

} // namespace

bool FloatingPanels() {
	return Floating().current();
}

void SetFloatingPanels(bool enabled) {
	if (Floating().current() == enabled) {
		return;
	}
	Storage().setValue(u"ui/floating_panels"_q, enabled);
	Storage().sync();
	Floating() = enabled;
}

rpl::producer<bool> FloatingPanelsValue() {
	return Floating().value();
}

bool GhostEnabled() {
	return Ghost().current();
}

void SetGhostEnabled(bool enabled) {
	if (Ghost().current() == enabled) {
		return;
	}
	Storage().setValue(u"ghost/enabled"_q, enabled);
	Storage().sync();
	Ghost() = enabled;
}

rpl::producer<bool> GhostValue() {
	return Ghost().value();
}

QString ForwardSignature() {
	return Storage().value(u"forward/signature"_q).toString();
}

void SetForwardSignature(const QString &signature) {
	Storage().setValue(u"forward/signature"_q, signature);
	Storage().sync();
}

QStringList Templates() {
	return Storage().value(u"templates/list"_q).toStringList();
}

void SetTemplates(const QStringList &list) {
	Storage().setValue(u"templates/list"_q, list);
	Storage().sync();
}

bool UpdateCheck() {
	return UpdateCheckVariable().current();
}

void SetUpdateCheck(bool enabled) {
	if (UpdateCheckVariable().current() == enabled) {
		return;
	}
	Storage().setValue(u"updates/check"_q, enabled);
	Storage().sync();
	UpdateCheckVariable() = enabled;
}

rpl::producer<bool> UpdateCheckValue() {
	return UpdateCheckVariable().value();
}

QString OfferedUpdate() {
	return Storage().value(u"updates/offered"_q).toString();
}

void SetOfferedUpdate(const QString &version) {
	Storage().setValue(u"updates/offered"_q, version);
	Storage().sync();
}

} // namespace MilliyGram
