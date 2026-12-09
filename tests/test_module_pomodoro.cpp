// SPDX-License-Identifier: AGPL-3.0-only
// SPDX-FileCopyrightText: 2025-2026 Fernando Nillsson Cidade
#include <QtTest>

#include <QApplication>
#include <QDialog>
#include <QDir>
#include <QSignalSpy>
#include <QTimer>

#include "test_common.hpp"
#include "source/modules/pomodoro/pomodoro_plugin.hpp"
#include "source/modules/pomodoro/Pomodoro/pomodoro_support.hpp"
#include "source/modules/pomodoro/Pomodoro/tmp_01_Tarefa.hpp"
#include "source/modules/pomodoro/Pomodoro/tmp_02_PomodoroTimer.hpp"
#include "source/modules/pomodoro/Pomodoro/tmp_03_GerenciadorTarefas.hpp"
#include "source/utils/UnifiedTaskStore.hpp"

using namespace source::plugin;
using namespace source::plugin::Pomodoro;
using namespace eisenpo_tests;

class TestModulePomodoro : public QObject {
    Q_OBJECT

private slots:
    void test_pomodoro_plugin_interface();
    void test_tarefa_serialization_and_normalization();
    void test_pomodoro_layout_helpers();
    void test_pomodoro_timer_state_and_cycles();
    void test_gerenciador_tarefas_kanban_and_persistence();
    void test_event_bus_messaging();
};

void TestModulePomodoro::test_pomodoro_plugin_interface()
{
    ScopedLocalAppData sandbox;
    QVERIFY(sandbox.is_valid());
    ScopedCurrentDir cwd(source_path());

    PomodoroPlugin plugin;
    QCOMPARE(plugin.plugin_id(), QStringLiteral("pomodoro"));
    QVERIFY(!plugin.display_name().isEmpty());
    QVERIFY(!plugin.open_menu_text().isEmpty());
    QVERIFY(!plugin.alarm_menu_text().isEmpty());
    QVERIFY(!plugin.automatic_mode_menu_text().isEmpty());
    QVERIFY(plugin.configured_cycles() >= 1);

    QWidget *widget = plugin.create_widget();
    QVERIFY(widget != nullptr);
    plugin.set_configured_cycles(6);
    QCOMPARE(plugin.configured_cycles(), 6);

    plugin.retranslate_ui();
    plugin.receive_eisenhower_task(QVariantMap{
        {QStringLiteral("id"), QStringLiteral("pomo-eisen-1")},
        {QStringLiteral("titulo"), QStringLiteral("Refatorar CMake")},
        {QStringLiteral("prioridade"), 1},
    });
    plugin.refresh_task_views();

    QCoreApplication::processEvents();
    delete widget;
}

void TestModulePomodoro::test_tarefa_serialization_and_normalization()
{
    QCOMPARE(Tarefa::normalizar_dominio(QVariant(-2)), 0);
    QCOMPARE(Tarefa::normalizar_dominio(QVariant(9)), 2);
    QVERIFY(!Tarefa::normalizar_prioridade(QStringLiteral("Importante e Urgente")).isEmpty());

    Tarefa t(QStringLiteral("Implementar Cache"),
             QStringLiteral("Detalhes técnicos"),
             {QStringLiteral("Etapa 1"), QStringLiteral("Etapa 2")},
             QStringLiteral("Importante e Urgente"),
             QStringLiteral("Doing"),
             QStringLiteral("task-p-100"),
             QStringLiteral("C:/temp/doc.pdf"),
             QStringLiteral("2026-12-20"),
             QStringLiteral("10:00"),
             1,
             QStringLiteral("#2E7D32"),
             QStringLiteral("eisenhower"));
    t.pomodoros_completados = 2;
    t.ciclos_totais = 4;
    QCOMPARE(source::utils::calcular_percentual_conclusao(t.pomodoros_completados, t.ciclos_totais), 50.0);

    const QVariantMap dict = t.to_dict();
    const auto restored = Tarefa::from_dict(dict);
    QVERIFY(restored.has_value());
    QCOMPARE(restored->titulo, QStringLiteral("Implementar Cache"));
    QCOMPARE(restored->status, QStringLiteral("Doing"));
    QCOMPARE(restored->pomodoros_completados, 2);
    QCOMPARE(restored->ciclos_totais, 4);
    QCOMPARE(restored->id, QStringLiteral("task-p-100"));

    QVERIFY(compat::task_identity_signature(*restored).startsWith(QStringLiteral("id:")));
    QVERIFY(compat::tasks_match(*restored, dict));
}

void TestModulePomodoro::test_pomodoro_layout_helpers()
{
    QCOMPARE(layout::normalized_ui_layout_key(QStringLiteral("robust/vertical")), QStringLiteral("robust:vertical"));
    QCOMPARE(layout::normalized_ui_layout_key(QStringLiteral("poca_horizontal")), QStringLiteral("poca:horizontal"));
    QCOMPARE(layout::normalized_ui_layout_key(QStringLiteral("unexpected")), QStringLiteral("simple:tabs"));
    QVERIFY(layout::is_robust_ui_layout(QStringLiteral("robust:tabs")));
    QVERIFY(layout::is_poca_ui_layout(QStringLiteral("poca:vertical")));
    QVERIFY(layout::is_vertical_panel_layout(QStringLiteral("simple:vertical")));
    QVERIFY(layout::is_horizontal_panel_layout(QStringLiteral("simple:horizontal")));
}

void TestModulePomodoro::test_pomodoro_timer_state_and_cycles()
{
    ScopedLocalAppData sandbox;
    QVERIFY(sandbox.is_valid());

    PomodoroTimer timer;
    QVERIFY(timer.em_foco);
    QCOMPARE(timer.ciclos_completados, 0);
    QVERIFY(!timer.timer_ativo);

    timer.toggle_timer();
    QVERIFY(timer.timer_ativo);
    timer.toggle_timer();
    QVERIFY(!timer.timer_ativo);

    QSignalSpy cycle_spy(&timer, &PomodoroTimer::ciclo_completado);
    QTimer dismiss_timer;
    dismiss_timer.setInterval(20);
    connect(&dismiss_timer, &QTimer::timeout, &dismiss_timer, []() {
        if (QWidget *modal = QApplication::activeModalWidget()) {
            if (auto *dlg = qobject_cast<QDialog *>(modal)) {
                dlg->accept();
            } else {
                modal->close();
            }
        }
    });
    dismiss_timer.start();
    timer.pular_ciclo();
    dismiss_timer.stop();

    QCOMPARE(cycle_spy.count(), 1);
    QCOMPARE(timer.ciclos_completados, 1);
    QVERIFY(!timer.em_foco);

    timer.resetar_timer();
    QVERIFY(!timer.timer_ativo);
    QVERIFY(!timer.em_foco);

    timer.resetar_ciclo();
    QVERIFY(timer.em_foco);
    QCOMPARE(timer.ciclos_completados, 0);

    timer.set_ciclos_permitidos(6);
    QCOMPARE(timer.ciclos_permitidos, 6);
}

void TestModulePomodoro::test_gerenciador_tarefas_kanban_and_persistence()
{
    ScopedLocalAppData sandbox;
    QVERIFY(sandbox.is_valid());

    GerenciadorTarefas gt;
    gt.limpar_todas_as_tarefas();

    Tarefa *added = gt._adicionar_tarefa_interna(
        QStringLiteral("Escrever Relatório"),
        QStringLiteral("Importante e Urgente"),
        QStringLiteral("Doing"),
        false,
        QStringLiteral("Resumo semanal"),
        QString(),
        QStringLiteral("2026-11-30"),
        QStringLiteral("15:00"),
        QStringLiteral("kanban-1"),
        false,
        1);
    QVERIFY(added != nullptr);
    QCOMPARE(gt.tarefas.size(), 1);

    added->ciclos_totais = 8;
    const auto discrepancies = gt.tarefas_em_progresso_com_meta_discrepante(4);
    QCOMPARE(discrepancies.size(), 1);

    gt.redefinir_ciclos_em_progresso(4);
    QCOMPARE(gt.tarefas.first().ciclos_totais, 4);

    gt.salvar_tarefas();
    const QVector<Tarefa> reloaded = gt.carregar_tarefas();
    QVERIFY(!reloaded.isEmpty());
}

void TestModulePomodoro::test_event_bus_messaging()
{
    auto *bus = compat::get_event_bus();
    QVERIFY(bus != nullptr);
    bus->clear_pending();

    QSignalSpy conceito_spy(bus, &compat::EventBus::conceito_atualizado);
    QSignalSpy tarefa_spy(bus, &compat::EventBus::tarefa_integracao);

    bus->send_conceito(QVariantMap{{QStringLiteral("titulo"), QStringLiteral("Grafos")}});
    bus->send_tarefa(QVariantMap{{QStringLiteral("titulo"), QStringLiteral("Implementar Dijkstra")}});

    QCOMPARE(conceito_spy.count(), 1);
    QCOMPARE(tarefa_spy.count(), 1);
    bus->clear_pending();
}

QTEST_MAIN(TestModulePomodoro)
#include "test_module_pomodoro.moc"
