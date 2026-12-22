/*
This file is part of MilliyGram Desktop,
an unofficial Telegram client based on Telegram Desktop.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#include "milliygram/mg_menu.h"

#include "history/history_item_components.h"
#include "lang/lang_keys.h"
#include "milliygram/mg_text.h"
#include "milliygram/mg_translit.h"
#include "ui/layers/generic_box.h"
#include "ui/layers/show.h"
#include "ui/widgets/buttons.h"
#include "ui/widgets/labels.h"
#include "ui/widgets/popup_menu.h"
#include "styles/style_boxes.h"
#include "styles/style_layers.h"
#include "styles/style_menu_icons.h"

#include <QtGui/QClipboard>
#include <QtGui/QGuiApplication>

namespace Mg {
namespace {

[[nodiscard]] QString ScriptName(Script script) {
	switch (script) {
	case Script::Cyrillic: return Tr("Kirill yozuvi");
	case Script::Latin: return Tr("Lotin yozuvi");
	case Script::NewLatin: return Tr("Yangi lotin yozuvi (2026)");
	}
	return QString();
}

void ConvertScriptBox(
		not_null<Ui::GenericBox*> box,
		std::shared_ptr<Ui::Show> show,
		const QString &text) {
	box->setTitle(TrValue("Yozuvni o'girish"));

	const auto from = DetectScript(text);
	const auto result = box->lifetime().make_state<QString>();
	auto links = std::vector<std::pair<Script, Ui::LinkButton*>>();
	for (const auto script : {
			Script::Cyrillic,
			Script::Latin,
			Script::NewLatin }) {
		if (script != from) {
			links.emplace_back(script, box->addRow(
				object_ptr<Ui::LinkButton>(box, ScriptName(script))));
		}
	}
	const auto label = box->addRow(object_ptr<Ui::FlatLabel>(
		box,
		QString(),
		st::boxLabel));
	label->setSelectable(true);
	const auto apply = [=](Script script) {
		*result = ConvertScript(text, script);
		label->setText(*result);
	};
	for (const auto &[script, link] : links) {
		link->setClickedCallback([=, script = script] { apply(script); });
	}
	apply(links.front().first);

	box->addButton(TrValue("Nusxa olish"), [=] {
		QGuiApplication::clipboard()->setText(*result);
		show->showToast(tr::lng_text_copied(tr::now));
	});
	box->addButton(tr::lng_close(), [=] { box->closeBox(); });
}

} // namespace

void AddCopyButtonTextAction(
		not_null<Ui::PopupMenu*> menu,
		const ClickHandlerPtr &link) {
	const auto button = std::dynamic_pointer_cast<ReplyMarkupClickHandler>(
		link);
	const auto text = button ? button->buttonText() : QString();
	if (text.isEmpty()) {
		return;
	}
	menu->addAction(Tr("Tugma matnini nusxalash"), [=] {
		QGuiApplication::clipboard()->setText(text);
	}, &st::menuIconCopy);
}

void AddConvertScriptAction(
		not_null<Ui::PopupMenu*> menu,
		std::shared_ptr<Ui::Show> show,
		const QString &text) {
	const auto letters = ranges::any_of(text, [](QChar ch) {
		return ch.isLetter();
	});
	if (!letters || (!IsUzbekInterface() && !LooksUzbek(text))) {
		return;
	}
	menu->addAction(Tr("Lotin ↔ kirill"), [=] {
		show->showBox(Box(ConvertScriptBox, show, text));
	}, &st::menuIconTranslate);
}

} // namespace Mg
