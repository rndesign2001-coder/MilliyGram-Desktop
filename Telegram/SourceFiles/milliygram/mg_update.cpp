/*
This file is part of MilliyGram Desktop,
an unofficial Telegram client based on Telegram Desktop.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#include "milliygram/mg_update.h"

#include "base/timer.h"
#include "core/application.h"
#include "core/file_utilities.h"
#include "lang/lang_keys.h"
#include "milliygram/mg_settings.h"
#include "milliygram/mg_text.h"
#include "ui/layers/generic_box.h"
#include "ui/widgets/labels.h"
#include "window/window_controller.h"
#include "styles/style_boxes.h"
#include "styles/style_layers.h"

#include <QtCore/QJsonArray>
#include <QtCore/QJsonDocument>
#include <QtCore/QJsonObject>
#include <QtCore/QRegularExpression>
#include <QtCore/QUrl>
#include <QtCore/QVersionNumber>
#include <QtNetwork/QNetworkAccessManager>
#include <QtNetwork/QNetworkReply>
#include <QtNetwork/QNetworkRequest>

namespace Mg {
namespace {

constexpr auto kFirstCheckDelay = 30 * crl::time(1000);
constexpr auto kCheckEach = 12 * 60 * 60 * crl::time(1000);
constexpr auto kRetryLocked = 60 * crl::time(1000);
constexpr auto kTimeout = 30 * 1000;
constexpr auto kMaxNotes = 1200;

const auto kReleaseUrl = "https://api.github.com/repos/"
	"rndesign2001-coder/MilliyGram-Desktop/releases/latest";
const auto kDownloadPrefix = "https://github.com/"
	"rndesign2001-coder/MilliyGram-Desktop/releases/";

struct Release {
	QString version;
	QString notes;
	QString page;
	QString setup;
	QString portable;
};

// Only our own releases are ever opened.
[[nodiscard]] QString CheckedUrl(const QString &url) {
	return url.startsWith(
		QString::fromLatin1(kDownloadPrefix),
		Qt::CaseInsensitive) ? url : QString();
}

[[nodiscard]] std::optional<Release> Parse(const QByteArray &bytes) {
	const auto object = QJsonDocument::fromJson(bytes).object();
	static const auto kTag = QRegularExpression(
		u"^desktop-v(\\d+(?:\\.\\d+){1,3})-b\\d+$"_q);
	const auto match = kTag.match(object.value(u"tag_name"_q).toString());
	const auto page = CheckedUrl(object.value(u"html_url"_q).toString());
	if (!match.hasMatch() || page.isEmpty()) {
		return std::nullopt;
	}
	auto result = Release{
		.version = match.captured(1),
		.notes = object.value(u"body"_q).toString().remove(
			u"**"_q).trimmed(),
		.page = page,
	};
	const auto assets = object.value(u"assets"_q).toArray();
	for (const auto &value : assets) {
		const auto asset = value.toObject();
		const auto name = asset.value(u"name"_q).toString();
		const auto url = CheckedUrl(
			asset.value(u"browser_download_url"_q).toString());
		if (name.endsWith(u".exe"_q, Qt::CaseInsensitive)) {
			result.setup = url;
		} else if (name.endsWith(u".zip"_q, Qt::CaseInsensitive)) {
			result.portable = url;
		}
	}
	return result;
}

[[nodiscard]] bool IsNewer(const QString &version) {
	return QVersionNumber::fromString(version)
		> QVersionNumber::fromString(QString::fromLatin1(MilliyGram::kVersion));
}

void UpdateBox(not_null<Ui::GenericBox*> box, const Release &release) {
	box->setTitle(TrValue("Yangi versiya chiqdi"));
	box->addRow(object_ptr<Ui::FlatLabel>(
		box,
		u"MilliyGram Desktop %1 → %2"_q.arg(
			QString::fromLatin1(MilliyGram::kVersion),
			release.version),
		st::boxLabel));
	if (!release.notes.isEmpty()) {
		const auto notes = (release.notes.size() > kMaxNotes)
			? (release.notes.left(kMaxNotes) + QChar(0x2026))
			: release.notes;
		box->addRow(object_ptr<Ui::FlatLabel>(box, notes, st::boxLabel));
	}
	box->addRow(object_ptr<Ui::FlatLabel>(
		box,
		TrValue("Fayl brauzerda yuklanadi. MilliyGram'ni yopib, uni ishga "
			"tushiring: chatlar va sozlamalar joyida qoladi."),
		st::boxDividerLabel));

	const auto download = [=](const QString &url) {
		return [=] {
			File::OpenUrl(url.isEmpty() ? release.page : url);
			box->closeBox();
		};
	};
	box->addButton(TrValue("Yuklab olish"), download(release.setup));
	box->addButton(TrValue("Keyinroq"), [=] { box->closeBox(); });
	if (!release.portable.isEmpty()) {
		box->addLeftButton(
			TrValue("Portativ (zip)"),
			download(release.portable));
	}
}

class Checker final {
public:
	Checker() : _timer([=] { check(false); }) {
	}

	void start() {
		_timer.callOnce(kFirstCheckDelay);
	}

	void check(bool manual) {
		_manual = _manual || manual;
		if (!_manual && !UpdateCheckEnabled()) {
			_timer.callOnce(kCheckEach);
			return;
		} else if (_reply) {
			return;
		}
		if (!_network) {
			_network = std::make_unique<QNetworkAccessManager>();
		}
		auto request = QNetworkRequest(
			QUrl(QString::fromLatin1(kReleaseUrl)));
		request.setHeader(
			QNetworkRequest::UserAgentHeader,
			u"MilliyGram-Desktop"_q);
		request.setRawHeader("Accept", "application/vnd.github+json");
		request.setTransferTimeout(kTimeout);
		_reply = _network->get(request);
		QObject::connect(_reply, &QNetworkReply::finished, [=] {
			finished();
		});
	}

private:
	void finished() {
		const auto reply = base::take(_reply);
		const auto manual = base::take(_manual);
		reply->deleteLater();
		_timer.callOnce(kCheckEach);

		const auto release = (reply->error() == QNetworkReply::NoError)
			? Parse(reply->readAll())
			: std::nullopt;
		if (!release) {
			if (manual) {
				toast(Tr("Tekshirib bo'lmadi. Internetni tekshirib, "
					"qayta urinib ko'ring."));
			}
		} else if (!IsNewer(release->version)) {
			if (manual) {
				toast(Tr("Sizda eng yangi versiya o'rnatilgan"));
			}
		} else if (manual
			|| MilliyGram::OfferedUpdate() != release->version) {
			offer(*release, manual);
		}
	}

	void offer(const Release &release, bool manual) {
		const auto window = Core::App().activePrimaryWindow();
		if (!window || Core::App().passcodeLocked()) {
			if (!manual) {
				_timer.callOnce(kRetryLocked);
			}
			return;
		}
		// Each version is offered by itself only once.
		MilliyGram::SetOfferedUpdate(release.version);
		window->show(Box(UpdateBox, release));
	}

	void toast(const QString &text) {
		if (const auto window = Core::App().activeWindow()) {
			window->showToast(text);
		}
	}

	std::unique_ptr<QNetworkAccessManager> _network;
	QNetworkReply *_reply = nullptr;
	base::Timer _timer;
	bool _manual = false;

};

// Never destroyed: the network manager must not outlive QApplication, and
// a static one would.
Checker *Instance = nullptr;

} // namespace

void SetupUpdateCheck() {
	if (!Instance) {
		Instance = new Checker();
		Instance->start();
	}
}

void CheckForUpdateNow() {
	if (Instance) {
		Instance->check(true);
	}
}

bool UpdateCheckEnabled() {
	return MilliyGram::UpdateCheck();
}

void SetUpdateCheckEnabled(bool enabled) {
	MilliyGram::SetUpdateCheck(enabled);
}

rpl::producer<bool> UpdateCheckEnabledValue() {
	return MilliyGram::UpdateCheckValue();
}

} // namespace Mg
