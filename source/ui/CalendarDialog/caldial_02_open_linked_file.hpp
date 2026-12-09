// SPDX-License-Identifier: AGPL-3.0-only
#pragma once

class QListWidgetItem;

namespace source::GerenciamentoUI {
class CalendarDialog;
}

namespace source::GerenciamentoUI::CalendarDialogModules {

void _open_linked_file(source::GerenciamentoUI::CalendarDialog *self, QListWidgetItem *item);

}  // namespace source::GerenciamentoUI::CalendarDialogModules
