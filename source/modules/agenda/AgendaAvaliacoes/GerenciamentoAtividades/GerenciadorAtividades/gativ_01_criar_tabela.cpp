// SPDX-License-Identifier: AGPL-3.0-only
#include "source/modules/agenda/AgendaAvaliacoes/GerenciamentoAtividades/Gerenciador_Atividades.hpp"
#include "source/utils/LogManager.hpp"

#include <QSqlError>
#include <QSqlQuery>

void GerenciamentoAtividades::criar_tabela() {
    if (!usa_atividades_locais()) {
        return;
    }
    QSqlQuery query(obter_conexao());
    if (!query.exec("CREATE TABLE IF NOT EXISTS atividades (id INTEGER PRIMARY KEY AUTOINCREMENT, data TEXT, tipo "
                    "TEXT, sequencia TEXT, nome TEXT, turma TEXT)")) {
        source::utils::LogManager::get_logger()->error(QString("Erro ao criar tabela de atividades: %1").arg(query.lastError().text()));
    }
    query.exec("CREATE INDEX IF NOT EXISTS idx_atividades_busca ON atividades(data, tipo, sequencia, nome, turma);");
}
