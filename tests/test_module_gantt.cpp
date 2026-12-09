// SPDX-License-Identifier: AGPL-3.0-only
// SPDX-FileCopyrightText: 2025-2026 Fernando Nillsson Cidade
#include <QtTest>

#include <QCoreApplication>
#include <QDate>
#include <QDateTime>
#include <QDir>
#include <QElapsedTimer>
#include <QTemporaryDir>
#include <QTime>
#include <QTimeZone>

#ifdef EISENPO_GANTT_HTTP_API_ENABLED
#include <QSignalSpy>
#include <QTcpSocket>
#include "source/modules/gantt/Gantt/api/HttpServer.hpp"
#include "source/modules/gantt/Gantt/api/RestApiController.hpp"
#endif

#include "test_common.hpp"
#include "source/modules/gantt/gantt_plugin.hpp"
#include "source/modules/gantt/Gantt/application/services/AuditService.hpp"
#include "source/modules/gantt/Gantt/application/services/Bim4DService.hpp"
#include "source/modules/gantt/Gantt/application/services/CsvExchangeService.hpp"
#include "source/modules/gantt/Gantt/application/services/FieldProgressService.hpp"
#include "source/modules/gantt/Gantt/application/services/PlanningEngineService.hpp"
#include "source/modules/gantt/Gantt/application/services/ScheduleService.hpp"
#include "source/modules/gantt/Gantt/application/services/SecurityService.hpp"
#include "source/modules/gantt/Gantt/application/services/WebhookDispatcher.hpp"
#include "source/modules/gantt/Gantt/domain/models/AuditLog.hpp"
#include "source/modules/gantt/Gantt/domain/models/BimLink.hpp"
#include "source/modules/gantt/Gantt/domain/models/Dependency.hpp"
#include "source/modules/gantt/Gantt/domain/models/GanttEnums.hpp"
#include "source/modules/gantt/Gantt/domain/models/Schedule.hpp"
#include "source/modules/gantt/Gantt/domain/models/ScheduleItem.hpp"
#include "source/modules/gantt/Gantt/domain/models/WorkCalendar.hpp"
#include "source/modules/gantt/Gantt/domain/rules/CpmEngine.hpp"
#include "source/modules/gantt/Gantt/domain/rules/DependencyValidator.hpp"
#include "source/modules/gantt/Gantt/infrastructure/connectors/MsProjectXmlConnector.hpp"
#include "source/modules/gantt/Gantt/infrastructure/persistence/GanttDatabase.hpp"

using namespace source::gantt;
using namespace source::plugin;
using namespace eisenpo_tests;

class TestModuleGantt : public QObject {
    Q_OBJECT

private slots:
    void test_dependency_validator_dag_and_cycles();
    void test_work_calendar_and_holidays();
    void test_cpm_engine_critical_path();
    void test_planning_engine_baselines_and_variance();
    void test_schedule_models_and_json_roundtrip();
    void test_gantt_database_sqlite_persistence();
    void test_schedule_service();
    void test_csv_exchange_roundtrip();
    void test_ms_project_xml_roundtrip();
    void test_field_progress_and_bim4d();
    void test_audit_service_and_webhook_dispatcher();
    void test_security_service_rbac_and_ratelimit();
    void test_http_server_loopback_and_bearer_auth();
    void test_gantt_plugin_interface();
};

void TestModuleGantt::test_dependency_validator_dag_and_cycles()
{
    const QList<QString> nodes{QStringLiteral("A"), QStringLiteral("B"), QStringLiteral("C"), QStringLiteral("D")};
    const QList<Dependency> acyclic{
        Dependency(QStringLiteral("A"), QStringLiteral("B"), DependencyType::FinishToStart, 0.0),
        Dependency(QStringLiteral("A"), QStringLiteral("C"), DependencyType::FinishToStart, 0.0),
        Dependency(QStringLiteral("B"), QStringLiteral("D"), DependencyType::FinishToStart, 0.0),
        Dependency(QStringLiteral("C"), QStringLiteral("D"), DependencyType::FinishToStart, 0.0),
    };

    const auto dag_check = DependencyValidator::check_cycles(nodes, acyclic);
    QVERIFY(!dag_check.has_cycle);

    QList<QString> sorted;
    QVERIFY(DependencyValidator::topological_sort(nodes, acyclic, sorted));
    QCOMPARE(sorted.size(), 4);
    QVERIFY(sorted.indexOf(QStringLiteral("A")) < sorted.indexOf(QStringLiteral("B")));
    QVERIFY(sorted.indexOf(QStringLiteral("B")) < sorted.indexOf(QStringLiteral("D")));

    QString err;
    QVERIFY(!DependencyValidator::can_add_dependency(nodes, acyclic,
        Dependency(QStringLiteral("D"), QStringLiteral("A")), &err));
    QVERIFY(!err.isEmpty());

    QVERIFY(!DependencyValidator::can_add_dependency(nodes, acyclic,
        Dependency(QStringLiteral("B"), QStringLiteral("B")), &err));

    QList<Dependency> cyclic = acyclic;
    cyclic.append(Dependency(QStringLiteral("D"), QStringLiteral("A")));
    const auto cycle_res = DependencyValidator::check_cycles(nodes, cyclic);
    QVERIFY(cycle_res.has_cycle);
}

void TestModuleGantt::test_work_calendar_and_holidays()
{
    WorkCalendar cal(QStringLiteral("Padrão Brasil"));
    const QDate monday(2026, 11, 23);
    const QDate saturday(2026, 11, 21);
    QVERIFY(cal.is_working_day(monday));
    QVERIFY(!cal.is_working_day(saturday));
    QCOMPARE(cal.working_hours_in_day(monday), 8.0);

    cal.add_holiday(monday, QStringLiteral("Feriado Teste"));
    QVERIFY(cal.is_holiday(monday));
    QVERIFY(!cal.is_working_day(monday));
    QCOMPARE(cal.holiday_name(monday), QStringLiteral("Feriado Teste"));

    const QDateTime start(monday, QTime(8, 0), QTimeZone::utc());
    const QDateTime after_one_day = cal.add_working_days(start, 1.0);
    QVERIFY(after_one_day > start);

    cal.remove_holiday(monday);
    QVERIFY(!cal.is_holiday(monday));
    QVERIFY(cal.is_working_day(monday));

    const WorkCalendar restored = WorkCalendar::from_json(cal.to_json());
    QCOMPARE(restored.name, cal.name);
}

void TestModuleGantt::test_cpm_engine_critical_path()
{
    Schedule schedule(QStringLiteral("CPM Benchmark"), QStringLiteral("PROJ-CPM"));

    ScheduleItem a(QStringLiteral("Fundação"));
    a.id = QStringLiteral("A");
    a.wbs_code = QStringLiteral("1.1");
    a.duration_hours = 16.0;

    ScheduleItem b(QStringLiteral("Estrutura"));
    b.id = QStringLiteral("B");
    b.wbs_code = QStringLiteral("1.2");
    b.duration_hours = 24.0;

    ScheduleItem c(QStringLiteral("Instalações"));
    c.id = QStringLiteral("C");
    c.wbs_code = QStringLiteral("1.3");
    c.duration_hours = 8.0;

    ScheduleItem d(QStringLiteral("Acabamento"));
    d.id = QStringLiteral("D");
    d.wbs_code = QStringLiteral("1.4");
    d.duration_hours = 8.0;

    QVERIFY(schedule.add_item(a));
    QVERIFY(schedule.add_item(b));
    QVERIFY(schedule.add_item(c));
    QVERIFY(schedule.add_item(d));

    QVERIFY(schedule.add_dependency(Dependency(QStringLiteral("A"), QStringLiteral("B"))));
    QVERIFY(schedule.add_dependency(Dependency(QStringLiteral("A"), QStringLiteral("C"))));
    QVERIFY(schedule.add_dependency(Dependency(QStringLiteral("B"), QStringLiteral("D"))));
    QVERIFY(schedule.add_dependency(Dependency(QStringLiteral("C"), QStringLiteral("D"))));

    const QDateTime start(QDate(2026, 6, 1), QTime(8, 0), QTimeZone::utc());
    const auto result = CpmEngine::calculate(schedule, start);
    QVERIFY2(result.success, qPrintable(result.error_message));

    const ScheduleItem *res_a = schedule.find_item(QStringLiteral("A"));
    const ScheduleItem *res_b = schedule.find_item(QStringLiteral("B"));
    const ScheduleItem *res_c = schedule.find_item(QStringLiteral("C"));
    const ScheduleItem *res_d = schedule.find_item(QStringLiteral("D"));
    QVERIFY(res_a && res_b && res_c && res_d);

    QVERIFY(res_a->critical);
    QVERIFY(res_b->critical);
    QVERIFY(!res_c->critical);
    QVERIFY(res_d->critical);
    QVERIFY(res_c->total_float_hours > 0.0);
    QVERIFY(qFuzzyCompare(res_a->total_float_hours, 0.0));
}

void TestModuleGantt::test_planning_engine_baselines_and_variance()
{
    Schedule sched(QStringLiteral("Baseline Check"), QStringLiteral("BL-1"));
    ScheduleItem item(QStringLiteral("Estrutura Metálica"));
    item.id = QStringLiteral("it-1");
    item.wbs_code = QStringLiteral("1.1");
    item.start_date = QDateTime(QDate(2026, 9, 1), QTime(8, 0), QTimeZone::utc());
    item.duration_hours = 16.0;
    QVERIFY(sched.add_item(item));

    PlanningEngineService engine;
    const auto cpm = engine.recalculate(sched);
    QVERIFY(cpm.success);

    const Baseline bl = engine.create_baseline(sched, QStringLiteral("BL Inicial"), QStringLiteral("engenheiro"));
    QVERIFY(!bl.id.isEmpty());
    QVERIFY(sched.baselines.contains(bl.id));

    QString err;
    QVERIFY2(engine.freeze_baseline(sched, bl.id, &err), qPrintable(err));
    QVERIFY(!engine.unfreeze_baseline(sched, bl.id, false, &err));
    QVERIFY2(engine.unfreeze_baseline(sched, bl.id, true, &err), qPrintable(err));

    ScheduleItem *ptr = sched.find_item(item.id);
    QVERIFY(ptr != nullptr);
    ptr->duration_hours = 32.0;
    QVERIFY(engine.recalculate(sched).success);

    const BaselineComparisonReport report = engine.compare_baseline(sched, bl.id);
    QCOMPARE(report.items.size(), 1);
    QVERIFY(report.items.first().current_duration_days >= report.items.first().baseline_duration_days);
}

void TestModuleGantt::test_schedule_models_and_json_roundtrip()
{
    Schedule s(QStringLiteral("Obra Teste"), QStringLiteral("PRJ-1"));
    ScheduleItem item(QStringLiteral("Escavação"));
    item.wbs_code = QStringLiteral("1.1");
    item.duration_hours = 16.0;
    item.percent_complete = 50.0;
    item.status = ActivityStatus::InProgress;
    QVERIFY(s.add_item(item));

    const QJsonObject json = s.to_json();
    const Schedule restored = Schedule::from_json(json);
    QCOMPARE(restored.name, s.name);
    QCOMPARE(restored.items.size(), 1);
    QCOMPARE(restored.items.value(item.id).percent_complete, 50.0);
}

void TestModuleGantt::test_gantt_database_sqlite_persistence()
{
    ScopedLocalAppData sandbox;
    QVERIFY(sandbox.is_valid());

    GanttDatabase db;
    const QString db_path = sandbox.file_path(QStringLiteral("gantt_test.sqlite"));
    QString err;
    QVERIFY2(db.initialize(db_path, &err), qPrintable(err));
    QVERIFY(db.is_open());

    Schedule sched(QStringLiteral("Cronograma SQLite"), QStringLiteral("SQL-1"));
    ScheduleItem it(QStringLiteral("Terraplanagem"));
    it.wbs_code = QStringLiteral("1.1");
    it.duration_hours = 16.0;
    QVERIFY(sched.add_item(it));

    QVERIFY2(db.save_schedule(sched, &err), qPrintable(err));
    const QList<Schedule> all = db.list_schedules(&err);
    QVERIFY(!all.isEmpty());

    Schedule loaded;
    QVERIFY2(db.load_schedule(sched.id, loaded, &err), qPrintable(err));
    QCOMPARE(loaded.id, sched.id);
    QCOMPARE(loaded.items.size(), 1);

    AuditLog log(QStringLiteral("Schedule"), sched.id, QStringLiteral("CREATE"), QStringLiteral("engineer1"), UserRole::Engineer);
    QVERIFY2(db.save_audit_log(log, &err), qPrintable(err));
    const QList<AuditLog> logs = db.load_audit_logs(QStringLiteral("Schedule"), sched.id, 10);
    QVERIFY(!logs.isEmpty());

    QVERIFY2(db.delete_schedule(sched.id, &err), qPrintable(err));
    db.close();
}

void TestModuleGantt::test_schedule_service()
{
    ScheduleService service;
    Schedule created = service.create_schedule(QStringLiteral("Residencial Alpha"), QStringLiteral("RES-1"), QStringLiteral("Desc"));
    QVERIFY(!created.id.isEmpty());
    QVERIFY(service.get_schedule(created.id) != nullptr);

    ScheduleItem i1(QStringLiteral("Tarefa 1"));
    i1.wbs_code = QStringLiteral("1");
    ScheduleItem i2(QStringLiteral("Tarefa 2"));
    i2.wbs_code = QStringLiteral("2");
    QString err;
    QVERIFY2(service.add_activity(created.id, i1, &err), qPrintable(err));
    QVERIFY2(service.add_activity(created.id, i2, &err), qPrintable(err));
    QVERIFY2(service.add_dependency(created.id, Dependency(i1.id, i2.id), &err), qPrintable(err));

    QVERIFY(service.delete_schedule(created.id));
    QCOMPARE(service.get_schedule(created.id), nullptr);
}

void TestModuleGantt::test_csv_exchange_roundtrip()
{
    QTemporaryDir temp_dir;
    QVERIFY(temp_dir.isValid());

    Schedule orig(QStringLiteral("CSV Export"));
    ScheduleItem a(QStringLiteral("Planejamento"));
    a.id = QStringLiteral("item-1");
    a.wbs_code = QStringLiteral("1.1");
    a.duration_hours = 8.0;
    a.start_date = QDateTime(QDate(2026, 7, 1), QTime(8, 0), QTimeZone::utc());
    a.end_date = QDateTime(QDate(2026, 7, 1), QTime(16, 0), QTimeZone::utc());
    ScheduleItem b(QStringLiteral("Execução"));
    b.id = QStringLiteral("item-2");
    b.wbs_code = QStringLiteral("1.2");
    b.duration_hours = 16.0;
    b.start_date = QDateTime(QDate(2026, 7, 2), QTime(8, 0), QTimeZone::utc());
    b.end_date = QDateTime(QDate(2026, 7, 3), QTime(16, 0), QTimeZone::utc());
    orig.add_item(a);
    orig.add_item(b);
    orig.add_dependency(Dependency(a.id, b.id));

    CsvExchangeService csv;
    const QString csv_file = QDir(temp_dir.path()).filePath(QStringLiteral("schedule.csv"));
    QString err;
    QVERIFY2(csv.export_to_file(orig, csv_file, &err), qPrintable(err));

    Schedule target(QStringLiteral("CSV Import"));
    const CsvImportResult res = csv.import_from_file(target, csv_file);
    QVERIFY(res.success);
    QCOMPARE(res.items_imported, 2);
}

void TestModuleGantt::test_ms_project_xml_roundtrip()
{
    QTemporaryDir temp_dir;
    QVERIFY(temp_dir.isValid());

    Schedule orig(QStringLiteral("MSP XML"));
    ScheduleItem a(QStringLiteral("Projeto Executivo"));
    a.wbs_code = QStringLiteral("1.1");
    a.duration_hours = 24.0;
    a.start_date = QDateTime(QDate(2026, 8, 1), QTime(8, 0), QTimeZone::utc());
    a.end_date = QDateTime(QDate(2026, 8, 3), QTime(17, 0), QTimeZone::utc());
    orig.add_item(a);

    MsProjectXmlConnector xml;
    const QString xml_path = QDir(temp_dir.path()).filePath(QStringLiteral("schedule.xml"));
    QString err;
    QVERIFY2(xml.export_to_file(orig, xml_path, &err), qPrintable(err));

    Schedule imported(QStringLiteral("MSP Imported"));
    QVERIFY2(xml.import_from_file(imported, xml_path, &err), qPrintable(err));
    QCOMPARE(imported.items.size(), 1);
}

void TestModuleGantt::test_field_progress_and_bim4d()
{
    Schedule sched(QStringLiteral("BIM 4D"));
    ScheduleItem wall(QStringLiteral("Alvenaria"));
    wall.id = QStringLiteral("wall-1");
    wall.wbs_code = QStringLiteral("2.1");
    wall.start_date = QDateTime(QDate(2026, 5, 1), QTime(8, 0), QTimeZone::utc());
    wall.end_date = QDateTime(QDate(2026, 5, 10), QTime(17, 0), QTimeZone::utc());
    wall.duration_hours = 80.0;
    sched.add_item(wall);

    Bim4DService bim;
    BimLink link(wall.id, QStringLiteral("2O2Fr$t4X7Zf8NOew3FLOH"), BimSource::IFC);
    link.category = QStringLiteral("IfcWall");
    link.level = QStringLiteral("Térreo");
    QVERIFY(bim.add_link(sched, link));

    const auto report_before = bim.simulate(sched, QDateTime(QDate(2026, 4, 15), QTime(12, 0), QTimeZone::utc()));
    QCOMPARE(report_before.total_elements, 1);
    QCOMPARE(report_before.unstarted_count, 1);

    FieldProgressService progress;
    bool callback_called = false;
    QVERIFY(progress.link_eisenhower_task(sched, wall.id, QStringLiteral("eisen-99")));
    progress.set_host_sync_callback([&](const QString &task_id, double pct, bool is_done) {
        callback_called = (task_id == QStringLiteral("eisen-99") && qFuzzyCompare(pct, 50.0) && !is_done);
    });
    QVERIFY(progress.record_progress(sched, wall.id, 50.0, QStringLiteral("Meio concluído")));
    QVERIFY(callback_called);

    const auto report_mid = bim.simulate(sched, QDateTime(QDate(2026, 5, 5), QTime(12, 0), QTimeZone::utc()));
    QCOMPARE(report_mid.planned_in_progress_count, 1);

    ScheduleItem *wall_ptr = sched.find_item(wall.id);
    QVERIFY(wall_ptr != nullptr);
    wall_ptr->status = ActivityStatus::NotStarted;
    const auto report_late = bim.simulate(sched, QDateTime(QDate(2026, 5, 15), QTime(12, 0), QTimeZone::utc()));
    QCOMPARE(report_late.delayed_overdue_count, 1);
}

void TestModuleGantt::test_audit_service_and_webhook_dispatcher()
{
    AuditService audit;
    audit.record_action(QStringLiteral("Schedule"), QStringLiteral("s-10"), QStringLiteral("CREATE"), QStringLiteral("tester"));
    QCOMPARE(audit.get_logs_for_entity(QStringLiteral("Schedule"), QStringLiteral("s-10")).size(), 1);
    QVERIFY(!audit.list_recent_logs(10).isEmpty());

    const QString sig1 = WebhookDispatcher::compute_signature("{\"event\":\"test\"}", QStringLiteral("local-test-secret"));
    const QString sig2 = WebhookDispatcher::compute_signature("{\"event\":\"test\"}", QStringLiteral("local-test-secret"));
    QVERIFY(!sig1.isEmpty());
    QCOMPARE(sig1, sig2);

    WebhookDispatcher dispatcher;
    const QString sub_id = dispatcher.register_subscription(
        QStringLiteral("http://127.0.0.1:9/hook"),
        QStringLiteral("local-test-secret"),
        {QStringLiteral("schedule.updated")});
    QVERIFY(!sub_id.isEmpty());
    QCOMPARE(dispatcher.list_subscriptions().size(), 1);

    dispatcher.dispatch_event(QStringLiteral("schedule.updated"), QJsonObject{{QStringLiteral("id"), QStringLiteral("s-10")}});
    QCOMPARE(dispatcher.list_deliveries(10).size(), 1);
    QVERIFY(dispatcher.remove_subscription(sub_id));
    QCOMPARE(dispatcher.list_subscriptions().size(), 0);
}

void TestModuleGantt::test_security_service_rbac_and_ratelimit()
{
    SecurityService sec;
    UserRole role = UserRole::Viewer;
    QString uid;
    QVERIFY(!sec.validate_token(QStringLiteral("eisen-admin-token-2026"), role, uid));
    QVERIFY(!sec.validate_token(QStringLiteral("eisen-engineer-token-2026"), role, uid));

    const QString token1 = sec.issue_token(QStringLiteral("eng_user"), UserRole::Engineer, 4);
    const QString token2 = sec.issue_token(QStringLiteral("eng_user"), UserRole::Engineer, 4);
    QVERIFY(token1.size() >= 64);
    QVERIFY(token1 != token2);

    QVERIFY(sec.validate_token(token1, role, uid));
    QCOMPARE(role, UserRole::Engineer);
    QCOMPARE(uid, QStringLiteral("eng_user"));

    QVERIFY(!sec.validate_token(QStringLiteral("invalid-token"), role, uid));

    QVERIFY(sec.can_view(UserRole::Viewer));
    QVERIFY(!sec.can_edit(UserRole::Viewer));
    QVERIFY(sec.can_edit(UserRole::Engineer));
    QVERIFY(!sec.can_administer(UserRole::Engineer));
    QVERIFY(sec.can_administer(UserRole::Admin));
    QVERIFY(sec.can_manage_baselines(UserRole::Admin));
    QVERIFY(sec.can_manage_baselines(UserRole::Engineer));
    QVERIFY(!sec.can_manage_baselines(UserRole::Manager));
    QVERIFY(!sec.can_manage_baselines(UserRole::Viewer));

    QVERIFY(sec.check_rate_limit(QStringLiteral("client-1"), 2));
    QVERIFY(sec.check_rate_limit(QStringLiteral("client-1"), 2));
    QVERIFY(!sec.check_rate_limit(QStringLiteral("client-1"), 2));
}

void TestModuleGantt::test_http_server_loopback_and_bearer_auth()
{
#ifdef EISENPO_GANTT_HTTP_API_ENABLED
    HttpServer server;
    QVERIFY2(!server.start(0, QStringLiteral("0.0.0.0"), false),
             "Non-loopback bind must be rejected unless explicitly permitted");
    QVERIFY(!server.is_listening());

    QVERIFY(server.start(0, QStringLiteral("127.0.0.1"), false));
    QVERIFY(server.is_listening());
    const quint16 port = server.server_port();
    QVERIFY(port > 0);

    SecurityService sec;
    RestApiController controller(nullptr, nullptr, nullptr, nullptr, nullptr, &sec, nullptr, &server);
    controller.register_endpoints();

    auto send_http = [port](const QByteArray &raw_request) -> QByteArray {
        QTcpSocket client;
        client.connectToHost(QStringLiteral("127.0.0.1"), port);
        if (!client.waitForConnected(1500)) {
            return {};
        }
        client.write(raw_request);
        client.flush();

        QByteArray response;
        QElapsedTimer timer;
        timer.start();
        while (timer.elapsed() < 2000) {
            QCoreApplication::processEvents();
            if (client.bytesAvailable() > 0) {
                response.append(client.readAll());
            }
            if (client.state() == QAbstractSocket::UnconnectedState && client.bytesAvailable() == 0 && !response.isEmpty()) {
                break;
            }
            client.waitForReadyRead(25);
            if (client.bytesAvailable() > 0) {
                response.append(client.readAll());
            }
        }
        return response;
    };

    const QByteArray unauth_resp = send_http("GET /api/v1/openapi.json HTTP/1.1\r\nHost: 127.0.0.1\r\n\r\n");
    QVERIFY2(unauth_resp.startsWith("HTTP/1.1 401"), qPrintable(QString::fromUtf8(unauth_resp)));
    QVERIFY(unauth_resp.contains("Access-Control-Allow-Origin: http://127.0.0.1"));

    const QByteArray bad_auth_resp = send_http(
        "GET /api/v1/schedules/s1 HTTP/1.1\r\nHost: 127.0.0.1\r\nAuthorization: Bearer eisen-admin-token-2026\r\n\r\n");
    QVERIFY2(bad_auth_resp.startsWith("HTTP/1.1 401"), qPrintable(QString::fromUtf8(bad_auth_resp)));

    const QString viewer_token = sec.issue_token(QStringLiteral("viewer"), UserRole::Viewer, 1);
    const QByteArray auth_req =
        QStringLiteral("GET /api/v1/openapi.json HTTP/1.1\r\nHost: 127.0.0.1\r\nAuthorization: Bearer %1\r\n\r\n")
            .arg(viewer_token)
            .toUtf8();
    const QByteArray auth_resp = send_http(auth_req);
    QVERIFY2(auth_resp.startsWith("HTTP/1.1 200"), qPrintable(QString::fromUtf8(auth_resp)));
    QVERIFY(auth_resp.contains("openapi"));

    server.stop();
    QVERIFY(!server.is_listening());
#else
    QSKIP("EISENPO_GANTT_HTTP_API_ENABLED is OFF");
#endif
}

void TestModuleGantt::test_gantt_plugin_interface()
{
    ScopedLocalAppData sandbox;
    QVERIFY(sandbox.is_valid());
    ScopedCurrentDir cwd(source_path());

    GanttPlugin plugin;
    QCOMPARE(plugin.plugin_id(), QStringLiteral("gantt"));
    QVERIFY(!plugin.display_name().isEmpty());
    QVERIFY(!plugin.open_menu_text().isEmpty());
    plugin.retranslate_ui();
    plugin.close_window();
}

QTEST_MAIN(TestModuleGantt)
#include "test_module_gantt.moc"
