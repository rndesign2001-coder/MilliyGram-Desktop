/*
This file is part of MilliyGram Desktop,
an unofficial Telegram client based on Telegram Desktop.

For license and copyright information please follow this link:
https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL
*/
#include "milliygram/mg_templates.h"

#include "base/weak_ptr.h"
#include "data/data_thread.h"
#include "lang/lang_keys.h"
#include "mainwidget.h"
#include "milliygram/mg_settings.h"
#include "milliygram/mg_text.h"
#include "ui/layers/generic_box.h"
#include "ui/widgets/buttons.h"
#include "ui/widgets/fields/input_field.h"
#include "ui/widgets/labels.h"
#include "ui/wrap/vertical_layout.h"
#include "window/window_session_controller.h"
#include "styles/style_boxes.h"
#include "styles/style_chat.h"
#include "styles/style_layers.h"
#include "styles/style_settings.h"

#include <QtCore/QMimeData>

namespace Mg {
namespace {

constexpr auto kMaxTemplates = 50;
constexpr auto kMaxLength = 4096;

void ListBox(
	not_null<Ui::GenericBox*> box,
	not_null<Window::SessionController*> controller,
	base::weak_ptr<Data::Thread> thread,
	bool insert,
	bool edit);

// An empty text removes the template. The index is of the opened list.
void SaveTemplate(int index, const QString &was, const QString &now) {
	auto list = MilliyGram::Templates();
	const auto valid = (index >= 0 && index < list.size())
		&& (list[index] == was);
	if (valid) {
		if (now.isEmpty()) {
			list.removeAt(index);
		} else {
			list[index] = now;
		}
	} else if (!now.isEmpty() && !list.contains(now)) {
		list.push_front(now);
		while (list.size() > kMaxTemplates) {
			list.pop_back();
		}
	}
	MilliyGram::SetTemplates(list);
}

void EditBox(
		not_null<Ui::GenericBox*> box,
		int index,
		const QString &was,
		Fn<void()> back) {
	box->setTitle(TrValue(was.isEmpty()
		? "Yangi shablon"
		: "Shablonni tahrirlash"));
	box->setWidth(st::boxWideWidth);
	const auto field = box->addRow(object_ptr<Ui::InputField>(
		box,
		st::factcheckField,
		Ui::InputField::Mode::MultiLine,
		TrValue("Masalan: manzil, karta raqami, \"hozir bandman\""),
		TextWithTags{ was }));
	field->setMaxLength(kMaxLength);
	field->setMaxHeight(st::boxWideWidth / 2);
	box->setFocusCallback([=] { field->setFocusFast(); });

	const auto close = [=] {
		const auto callback = back;
		box->closeBox();
		callback();
	};
	const auto save = [=] {
		const auto now = field->getLastText().trimmed();
		if (now.isEmpty()) {
			field->showError();
			return;
		}
		SaveTemplate(index, was, now);
		close();
	};
	field->submits() | rpl::on_next(save, field->lifetime());
	box->addButton(tr::lng_settings_save(), save);
	box->addButton(tr::lng_cancel(), close);
	if (!was.isEmpty()) {
		box->addLeftButton(TrValue("O'chirish"), [=] {
			SaveTemplate(index, was, QString());
			close();
		});
	}
}

void ListBox(
		not_null<Ui::GenericBox*> box,
		not_null<Window::SessionController*> controller,
		base::weak_ptr<Data::Thread> thread,
		bool insert,
		bool edit) {
	const auto reopen = crl::guard(controller, [=](bool editing) {
		controller->show(
			Box(ListBox, controller, thread, insert, editing));
	});
	const auto openEditor = [=](int index, const QString &was) {
		// Closing the box may destroy everything captured here.
		const auto window = controller;
		auto next = Box(EditBox, index, was, Fn<void()>([=] {
			reopen(edit);
		}));
		box->closeBox();
		window->show(std::move(next));
	};

	box->setTitle(TrValue(edit ? "Qaysi shablon?" : "Tezkor shablonlar"));
	const auto list = MilliyGram::Templates();
	if (list.isEmpty()) {
		box->addRow(object_ptr<Ui::FlatLabel>(
			box,
			TrValue("Hali shablon yo'q. Ko'p yoziladigan gaplarni qo'shing, "
				"keyin bir bosishda yozish maydoniga qo'yiladi."),
			st::boxLabel));
	}
	for (auto i = 0; i != int(list.size()); ++i) {
		const auto text = list[i];
		const auto button = box->addRow(
			object_ptr<Ui::SettingsButton>(
				box,
				rpl::single(text.simplified()),
				st::settingsButtonNoIcon),
			style::margins());
		button->setClickedCallback([=] {
			if (edit) {
				openEditor(i, text);
				return;
			}
			const auto strong = thread.get();
			const auto window = controller;
			auto data = QMimeData();
			data.setText(text);
			box->closeBox();
			if (strong) {
				window->content()->textDrop(strong, &data);
			}
		});
	}

	box->addButton(TrValue("+ Yangi"), [=] { openEditor(-1, QString()); });
	box->addButton(tr::lng_close(), [=] { box->closeBox(); });
	if (insert && !list.isEmpty()) {
		box->addLeftButton(TrValue(edit ? "Tayyor" : "Tahrirlash"), [=] {
			const auto callback = reopen;
			const auto editing = !edit;
			box->closeBox();
			callback(editing);
		});
	}
}

} // namespace

void ShowTemplatesBox(
		not_null<Window::SessionController*> controller,
		Data::Thread *thread) {
	controller->show(Box(
		ListBox,
		controller,
		thread ? base::make_weak(thread) : base::weak_ptr<Data::Thread>(),
		(thread != nullptr),
		(thread == nullptr)));
}

} // namespace Mg
