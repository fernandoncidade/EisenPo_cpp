// SPDX-License-Identifier: AGPL-3.0-only
#include "source/modules/agenda/AgendaAvaliacoes/GerenciamentoInterfaceGrafica/Interface_Grafica.hpp"

#include <QShowEvent>

void InterfaceGerenciadorAtividades::showEvent(QShowEvent *event) {
    QMainWindow::showEvent(event);
    center_on_screen();
}
