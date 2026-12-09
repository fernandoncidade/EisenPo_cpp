// SPDX-License-Identifier: AGPL-3.0-only
#pragma once
#include "source/modules/pomodoro/Pomodoro/tmp_03_GerenciadorTarefas.hpp"
namespace source::plugin::Pomodoro::GerenciadorTarefasFns {
void adicionar_tarefa_externa(GerenciadorTarefas &self, const QString &titulo, const QString &prioridade = QStringLiteral("Importante e Urgente"), const QString &description = QString(), const QString &file_path = QString(), const QString &date = QString(), const QString &time = QString(), const QString &status = QStringLiteral("Todo"), const QString &task_id = QString(), bool sincronizada_com_eisenhower = true, int dominio = -1, const QString &cor_texto = QString());
}
