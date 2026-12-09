// SPDX-License-Identifier: AGPL-3.0-only
#pragma once

#include <QWidget>

namespace source::language {
class GerenciadorTraducao;
}

namespace source::GerenciamentoUI {

bool ensure_first_run_terms_accepted(source::language::GerenciadorTraducao *translation_manager,
                                     QWidget *parent = nullptr);

}  // namespace source::GerenciamentoUI
