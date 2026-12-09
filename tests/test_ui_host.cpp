// SPDX-License-Identifier: AGPL-3.0-only
// SPDX-FileCopyrightText: 2025-2026 Fernando Nillsson Cidade
#include <QtTest>

#include <QCheckBox>
#include <QComboBox>
#include <QDate>
#include <QDir>
#include <QFileInfo>
#include <QLineEdit>
#include <QListWidget>
#include <QMenu>
#include <QMenuBar>
#include <QPushButton>
#include <QSignalSpy>

#include "test_common.hpp"
#include "source/app/app_01_eisenhower_matrix_app.hpp"
#include "source/language/tr_01_gerenciadorTraducao.hpp"
#include "source/ui/ui_02_OpcoesSobre.hpp"
#include "source/ui/ui_10_BadgeCalendarWidget.hpp"
#include "source/ui/ui_13_RotatedTabButton.hpp"
#include "source/ui/ui_16_YearCalendarWidget.hpp"
#include "source/utils/UnifiedTaskStore.hpp"

using namespace source;
using namespace source::GerenciamentoUI;
using namespace source::language;
using namespace source::utils;
using namespace eisenpo_tests;

class TestUiHost : public QObject {
    Q_OBJECT

private slots:
    void test_gerenciador_traducao();
    void test_opcoes_sobre_and_assets();
    void test_badge_calendar_widget();
    void test_year_calendar_widget();
    void test_rotated_tab_button();
    void test_eisenhower_matrix_app_offscreen();
};

void TestUiHost::test_gerenciador_traducao()
{
    ScopedLocalAppData sandbox;
    QVERIFY(sandbox.is_valid());
    ScopedCurrentDir cwd(source_path());

    GerenciadorTraducao mgr;
    QVERIFY(!mgr.idiomas_disponiveis().isEmpty());

    QVERIFY(mgr.definir_idioma(QStringLiteral("en_US")));
    QCOMPARE(mgr.obter_idioma_atual(), QStringLiteral("en_US"));

    QVERIFY(mgr.definir_idioma(QStringLiteral("pt_BR")));
    QCOMPARE(mgr.obter_idioma_atual(), QStringLiteral("pt_BR"));
}

void TestUiHost::test_opcoes_sobre_and_assets()
{
    ScopedCurrentDir cwd(source_path());
    ScopedAppIdentity guard("EISENPO");

    const QString lic_pt = OpcoesSobre::LICENSE_TEXT_PT_BR(true, true, true, true);
    const QString lic_en = OpcoesSobre::LICENSE_TEXT_EN_US(true, true, true, true);
    QVERIFY(!lic_pt.isEmpty());
    QVERIFY(!lic_en.isEmpty());
    QVERIFY(lic_pt.contains(QStringLiteral("9MW96RN044TT")));
    QVERIFY(lic_en.contains(QStringLiteral("9MW96RN044TT")));

    const QStringList forbidden{
        QStringLiteral("F1FFF36E"),
        QStringLiteral("9P289X0185C3"),
        QStringLiteral("9NN8Z5Z700TM"),
        QStringLiteral("9PJMT90R953K"),
    };
    for (const QString &bad : forbidden) {
        QVERIFY2(!lic_pt.contains(bad), qPrintable(QStringLiteral("Forbidden identifier found in LICENSE_TEXT_PT_BR: %1").arg(bad)));
        QVERIFY2(!lic_en.contains(bad), qPrintable(QStringLiteral("Forbidden identifier found in LICENSE_TEXT_EN_US: %1").arg(bad)));
    }

    QVERIFY(!OpcoesSobre::NOTICE_TEXT_PT_BR(false, false, false, false).isEmpty());
    QVERIFY(!OpcoesSobre::NOTICE_TEXT_EN_US(true, true, true, true).isEmpty());
    QVERIFY(!OpcoesSobre::ABOUT_TEXT_PT_BR(true, true, true, true).isEmpty());
    QVERIFY(!OpcoesSobre::ABOUT_TEXT_EN_US(true, true, true, true).isEmpty());
    QVERIFY(!OpcoesSobre::Privacy_Policy_pt_BR(true, true, true, true).isEmpty());
    QVERIFY(!OpcoesSobre::Privacy_Policy_en_US(true, true, true, true).isEmpty());
    QVERIFY(!OpcoesSobre::History_APP_pt_BR(true, true, true, true).isEmpty());
    QVERIFY(!OpcoesSobre::History_APP_en_US(true, true, true, true).isEmpty());
    QVERIFY(!OpcoesSobre::RELEASE_NOTES_pt_BR(true, true, true, true).isEmpty());
    QVERIFY(!OpcoesSobre::RELEASE_NOTES_en_US(true, true, true, true).isEmpty());
    QVERIFY(!OpcoesSobre::About_Documents_pt_BR(true, true, true, false, true).isEmpty());
    QVERIFY(!OpcoesSobre::License_Documents_en_US(true, true, true, false, true).isEmpty());
    QVERIFY(!OpcoesSobre::Contract_Documents_pt_BR(true, true, true, true).isEmpty());
    QVERIFY(!OpcoesSobre::Copyright_Documents_en_US(true, true, true, true).isEmpty());
    QVERIFY(!OpcoesSobre::Notice_Documents_pt_BR(true, true, true, true).isEmpty());
    QVERIFY(!OpcoesSobre::Privacy_Policy_Documents_en_US(true, true, true, true).isEmpty());
}

void TestUiHost::test_badge_calendar_widget()
{
    BadgeCalendarWidget calendar;
    calendar.resize(420, 320);

    const QDate target_date(2026, 11, 22);
    const QString iso = target_date.toString(Qt::ISODate);

    calendar.set_task_counts({iso, iso, QStringLiteral("2026-11-23")});
    calendar.set_task_tooltip_map({{iso, {QStringLiteral("Revisar arquitetura"), QStringLiteral("Escrever testes")}}});
    calendar.setSelectedDate(target_date);
    calendar.refresh_all_cells();
    calendar.show();
    calendar.repaint();

    QCOMPARE(calendar.get_month_count(2026, 11), 3);
    QVERIFY(calendar.get_week_count(target_date.weekNumber()) >= 2);
}

void TestUiHost::test_year_calendar_widget()
{
    YearCalendarWidget year_cal;
    year_cal.resize(480, 360);
    year_cal.setLocale(QLocale(QLocale::Portuguese, QLocale::Brazil));
    year_cal.setYear(2026);
    QCOMPARE(year_cal.year(), 2026);

    QMap<QPair<int, int>, int> counts;
    counts.insert({2026, 11}, 5);
    QMap<QPair<int, int>, QStringList> tooltips;
    tooltips.insert({2026, 11}, {QStringLiteral("Marco 1"), QStringLiteral("Entrega Final")});
    year_cal.set_month_data(counts, tooltips);

    const QDate nov(2026, 11, 1);
    year_cal.setSelectedDate(nov);
    QCOMPARE(year_cal.selectedDate().month(), 11);
    QCOMPARE(year_cal.month_counts().value({2026, 11}), 5);

    year_cal.show();
    year_cal.repaint();
}

void TestUiHost::test_rotated_tab_button()
{
    RotatedTabButton btn(QStringLiteral("Matriz"), nullptr, TabOrientation::Vertical);
    btn.setSizeReferenceTexts({QStringLiteral("Matriz"), QStringLiteral("Cronograma")});

    bool clicked = false;
    btn.setClickHandler([&]() { clicked = true; });
    btn.resize(36, 120);
    btn.show();
    btn.repaint();

    QTest::mouseClick(&btn, Qt::LeftButton);
    QVERIFY(clicked);

    btn.setOrientation(TabOrientation::Horizontal);
    QCOMPARE(btn.orientation(), TabOrientation::Horizontal);
    btn.setText(QStringLiteral("Feynman"));
    QCOMPARE(btn.text(), QStringLiteral("Feynman"));
}

void TestUiHost::test_eisenhower_matrix_app_offscreen()
{
    ScopedLocalAppData sandbox;
    QVERIFY(sandbox.is_valid());
    ScopedAppIdentity guard("EISENPO");
    ScopedCurrentDir cwd(source_path());

    GerenciadorTraducao tm;
    tm.definir_idioma(QStringLiteral("pt_BR"));

    EisenhowerMatrixApp app(&tm);
    QVERIFY(app.quadrant1_list != nullptr);
    QVERIFY(app.quadrant2_list != nullptr);
    QVERIFY(app.task_input != nullptr);
    QVERIFY(!app.windowTitle().isEmpty());

    QVERIFY(app.has_pomodoro_plugin());
    QVERIFY(app.has_feynman_plugin());
    QVERIFY(app.has_agenda_plugin());
    QVERIFY(app.has_gantt_plugin());
    QVERIFY(app.plugin_status_report().size() >= 4);

    QVERIFY(app.set_task_layout(EisenhowerMatrixApp::TaskLayoutMode::Matrix2x2, false));
    QCOMPARE(app.current_task_layout(), EisenhowerMatrixApp::TaskLayoutMode::Matrix2x2);
    QVERIFY(app.set_task_layout(EisenhowerMatrixApp::TaskLayoutMode::Quadrants, false));
    QCOMPARE(app.current_task_layout(), EisenhowerMatrixApp::TaskLayoutMode::Quadrants);
    QVERIFY(app.set_task_layout(EisenhowerMatrixApp::TaskLayoutMode::TabsHorizontal, false));
    QCOMPARE(app.current_task_layout(), EisenhowerMatrixApp::TaskLayoutMode::TabsHorizontal);
    QVERIFY(app.set_task_layout(EisenhowerMatrixApp::TaskLayoutMode::Tabs, false));

    app.set_poca_layout_active(true, false);
    QVERIFY(app.poca_layout_active());
    app.set_poca_layout_active(false, false);

    QVERIFY(app.set_task_sort_mode(EisenhowerMatrixApp::TaskSortMode::AlphabeticalAscending, false));
    QVERIFY(app.has_active_task_sort());

    app.set_sync_eisenhower_enabled(false);
    app.task_input->setText(QStringLiteral("Implementar suite de testes C++23"));
    app.quadrant_selector->setCurrentIndex(0);
    app.add_task();
    QCoreApplication::processEvents();

    bool found_task = false;
    for (int i = 0; i < app.quadrant1_list->count(); ++i) {
        if (app.quadrant1_list->item(i)->text().contains(QStringLiteral("Implementar suite de testes"))) {
            found_task = true;
            break;
        }
    }
    QVERIFY(found_task);

    app.save_tasks_now();
    QVERIFY(QFileInfo::exists(app.tasks_path));
    const QVariantList saved_records = UnifiedTaskStore::load_records(app.tasks_path);
    QVERIFY(!saved_records.isEmpty());

    app.definir_idioma(QStringLiteral("en_US"));
    app.atualizar_textos();
    app.refresh_module_task_counter();
    QCoreApplication::processEvents();
}

QTEST_MAIN(TestUiHost)
#include "test_ui_host.moc"
