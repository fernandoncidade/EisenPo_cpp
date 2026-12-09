// SPDX-License-Identifier: AGPL-3.0-only
// SPDX-FileCopyrightText: 2025-2026 Fernando Nillsson Cidade
#include <QtTest>

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QIcon>
#include <expected>
#include <ranges>

#include "test_common.hpp"
#include "source/utils/AppConfig.hpp"
#include "source/utils/ApplicationPathUtils.hpp"
#include "source/utils/BarraTitulosUtils.hpp"
#include "source/utils/CaminhoPersistenteUtils.hpp"
#include "source/utils/FeynmanLabelsConfig.hpp"
#include "source/utils/IconUtils.hpp"
#include "source/utils/LogManager.hpp"
#include "source/utils/PluginRegistry.hpp"
#include "source/utils/UnifiedTaskStore.hpp"

using namespace source::utils;
using namespace eisenpo_tests;

class TestCoreUtils : public QObject {
    Q_OBJECT

private slots:
    void test_cpp23_standard_and_utf8_support();
    void test_app_config_identity();
    void test_barra_titulos_utils();
    void test_percentual_conclusao();
    void test_application_path_utils();
    void test_caminho_persistente_and_legacy_migration();
    void test_feynman_labels_config();
    void test_icon_utils();
    void test_log_manager();
    void test_plugin_registry();
};

void TestCoreUtils::test_cpp23_standard_and_utf8_support()
{
#if defined(_MSVC_LANG)
    QVERIFY2(_MSVC_LANG >= 202302L, "MSVC build must use C++23 (/std:c++23latest or /std:c++23)");
#else
    QVERIFY2(__cplusplus >= 202302L, "Compiler must target C++23 or newer");
#endif

    const auto parse_positive = [](int val) -> std::expected<int, QString> {
        if (val <= 0) {
            return std::unexpected(QStringLiteral("Non-positive value"));
        }
        return val * 2;
    };
    const auto ok_res = parse_positive(21);
    QVERIFY(ok_res.has_value());
    QCOMPARE(ok_res.value(), 42);
    QVERIFY(!parse_positive(-1).has_value());

    const std::array<int, 4> nums{1, 2, 3, 4};
    int even_sum = 0;
    for (int v : nums | std::views::filter([](int x) { return x % 2 == 0; })) {
        even_sum += v;
    }
    QCOMPARE(even_sum, 6);

    const QString pt_utf8 = QString::fromUtf8("Ação, Revisão Técnica, Conceito, Caçamba");
    QCOMPARE(pt_utf8.toUtf8().constData(), "Ação, Revisão Técnica, Conceito, Caçamba");
}

void TestCoreUtils::test_app_config_identity()
{
    QCOMPARE(AppConfig::normalized_build_target_name(QStringLiteral("eisenpo")), QStringLiteral("EISENPO"));
    QCOMPARE(AppConfig::normalized_build_target_name(QStringLiteral("APP_EISENHOWER")), QStringLiteral("EISENPO"));
    QVERIFY(AppConfig::normalized_build_target_name(QStringLiteral("unknown")).isEmpty());

    ScopedAppIdentity guard("EISENPO");
    QVERIFY(!AppConfig::is_lumen());
    QCOMPARE(AppConfig::build_target_name(), QStringLiteral("EISENPO"));
    QCOMPARE(AppConfig::assets_subdir_name(), QStringLiteral("eisenhower"));
    QCOMPARE(AppConfig::local_app_data_dir_name(), QStringLiteral("EisenPo"));
    QCOMPARE(AppConfig::app_display_name(), QStringLiteral("EisenPo"));
    QCOMPARE(AppConfig::default_window_icon_name(), QStringLiteral("eisenpo.ico"));
    QCOMPARE(AppConfig::unified_tasks_schema_name(), QStringLiteral("eisenpo_unified_tasks"));
    QCOMPARE(AppConfig::legacy_unified_tasks_schema_name(), QStringLiteral("eisenhower_unified_tasks"));
}

void TestCoreUtils::test_barra_titulos_utils()
{
    QCOMPARE(nome_aplicacao_marca(), QStringLiteral("EisenPo"));
    QVERIFY(titulo_janela_principal().contains(QStringLiteral("EisenPo")));
    QVERIFY(titulo_janela_sobre().contains(QStringLiteral("EisenPo")));
    QVERIFY(titulo_janela_manual().contains(QStringLiteral("EisenPo")));
    QVERIFY(titulo_janela_compilador_traducoes().contains(QStringLiteral("EisenPo")));
}

void TestCoreUtils::test_percentual_conclusao()
{
    QCOMPARE(calcular_percentual_conclusao(0, 4), 0.0);
    QCOMPARE(calcular_percentual_conclusao(1, 4), 25.0);
    QCOMPARE(calcular_percentual_conclusao(2, 4), 50.0);
    QCOMPARE(calcular_percentual_conclusao(4, 4), 100.0);
    QCOMPARE(calcular_percentual_conclusao(10, 4), 100.0);
    QCOMPARE(calcular_percentual_conclusao(-5, 4), 0.0);
    QCOMPARE(calcular_percentual_conclusao(2, 0), 0.0);
}

void TestCoreUtils::test_application_path_utils()
{
    ScopedCurrentDir cwd(source_path());

    const QString base = get_app_base_path();
    QVERIFY(!base.isEmpty());
    QVERIFY(QDir(base).exists());

    const QString eisen_assets = get_assets_base_path();
    QVERIFY(!eisen_assets.isEmpty());
    QVERIFY(QDir(eisen_assets).exists());

    const QString eula_path = get_text_file_path(QStringLiteral("EULA_pt_BR.txt"), QStringLiteral("EULA"));
    QVERIFY(!eula_path.isEmpty());
    QVERIFY2(QFileInfo::exists(eula_path), qPrintable(eula_path));

    const QString eula_text = load_text_file(QStringLiteral("EULA_pt_BR.txt"), QStringLiteral("EULA"));
    QVERIFY(!eula_text.isEmpty());
}

void TestCoreUtils::test_caminho_persistente_and_legacy_migration()
{
    ScopedLocalAppData sandbox;
    QVERIFY(sandbox.is_valid());

    const QString legacy_dir = sandbox.file_path(QStringLiteral("EisenhowerOrganizer"));
    QVERIFY(QDir().mkpath(QDir(legacy_dir).filePath(QStringLiteral("logs"))));

    {
        QFile legacy_tasks(QDir(legacy_dir).filePath(QStringLiteral("tarefas.json")));
        QVERIFY(legacy_tasks.open(QIODevice::WriteOnly | QIODevice::Truncate));
        legacy_tasks.write("{\"legacy_seed\":true}\n");
    }
    {
        QFile legacy_log(QDir(legacy_dir).filePath(QStringLiteral("logs/sample.log")));
        QVERIFY(legacy_log.open(QIODevice::WriteOnly | QIODevice::Truncate));
        legacy_log.write("sample\n");
    }

    const QString eisenpo_dir = obter_caminho_persistente();
    QVERIFY(QDir(eisenpo_dir).exists());
    QVERIFY(eisenpo_dir.contains(QStringLiteral("EisenPo")));

    const QString migrated_tasks = QDir(eisenpo_dir).filePath(QStringLiteral("tarefas.json"));
    const QString migrated_marker = QDir(eisenpo_dir).filePath(QStringLiteral(".eisenpo_persistence_migrated"));
    const QString migrated_log = QDir(eisenpo_dir).filePath(QStringLiteral("logs/sample.log"));
    QVERIFY(QFileInfo::exists(migrated_tasks));
    QVERIFY(QFileInfo::exists(migrated_marker));
    QVERIFY(QFileInfo::exists(migrated_log));

    // Second call must be idempotent and preserve user modifications in EisenPo dir.
    {
        QFile edit_file(migrated_tasks);
        QVERIFY(edit_file.open(QIODevice::WriteOnly | QIODevice::Truncate));
        edit_file.write("{\"eisenpo_custom\":true}\n");
    }

    QCOMPARE(obter_caminho_persistente(), eisenpo_dir);
    QFile verify_file(migrated_tasks);
    QVERIFY(verify_file.open(QIODevice::ReadOnly));
    QCOMPARE(QString::fromUtf8(verify_file.readAll()).trimmed(), QStringLiteral("{\"eisenpo_custom\":true}"));
}

void TestCoreUtils::test_feynman_labels_config()
{
    ScopedLocalAppData sandbox;
    QVERIFY(sandbox.is_valid());

    QVERIFY(feynman_label_config_file_path().endsWith(QStringLiteral("feynman_rotulos_config.json")));
    QCOMPARE(get_feynman_key_id(FeynmanLabelKey::Concept), QStringLiteral("concept"));
    QCOMPARE(feynman_key_from_id(QStringLiteral("gaps")), FeynmanLabelKey::Gaps);
    QVERIFY(!feynman_key_from_id(QStringLiteral("nonexistent")).has_value());

    QVERIFY(!get_default_feynman_label(FeynmanLabelKey::Concept, false).isEmpty());
    QVERIFY(!get_default_feynman_label(FeynmanLabelKey::Concept, true).isEmpty());
    QVERIFY(!get_feynman_placeholder(FeynmanLabelKey::Explanation, false).isEmpty());

    QVERIFY(!is_feynman_label_customized(FeynmanLabelKey::Concept));

    QMap<QString, QString> custom;
    custom.insert(get_feynman_key_id(FeynmanLabelKey::Concept), QStringLiteral("Ideia Central"));
    QVERIFY(save_feynman_custom_labels(custom));

    const QMap<QString, QString> loaded = load_feynman_custom_labels();
    QCOMPARE(loaded.value(QStringLiteral("concept")), QStringLiteral("Ideia Central"));
    QVERIFY(is_feynman_label_customized(FeynmanLabelKey::Concept));
    QCOMPARE(get_effective_feynman_label(FeynmanLabelKey::Concept, false), QStringLiteral("Ideia Central"));

    QVERIFY(restore_feynman_default_labels());
    QVERIFY(!is_feynman_label_customized(FeynmanLabelKey::Concept));
}

void TestCoreUtils::test_icon_utils()
{
    ScopedCurrentDir cwd(source_path());

    QCOMPARE(get_default_window_icon_name(), QStringLiteral("eisenpo.ico"));
    const QString icon_path = get_default_window_icon_path();
    QVERIFY(!icon_path.isEmpty());
    QVERIFY2(QFileInfo::exists(icon_path), qPrintable(icon_path));

    const QString cal_icon = get_icon_path(QStringLiteral("calendar.png"));
    QVERIFY(!cal_icon.isEmpty());
    QVERIFY2(QFileInfo::exists(cal_icon), qPrintable(cal_icon));
}

void TestCoreUtils::test_log_manager()
{
    ScopedLocalAppData sandbox;
    QVERIFY(sandbox.is_valid());

    const QString isolated_log = sandbox.file_path(QStringLiteral("test_core.log"));
    ScopedEnvVar log_env(AppConfig::runtime_log_file_env_var(), isolated_log.toUtf8());

    QCOMPARE(LogManager::ensure_unicode(QStringLiteral("Teste Ação")), QStringLiteral("Teste Ação"));
    const QByteArray invalid_utf8("\xFF\xFE" "abc", 5);
    const QString decoded = LogManager::ensure_unicode(invalid_utf8);
    QVERIFY(!decoded.isEmpty());

    LogManager *logger = LogManager::get_logger();
    QVERIFY(logger != nullptr);
    logger->info(QStringLiteral("Unit test info message"));
    logger->warning(QStringLiteral("Unit test warning message"));
    logger->error(QStringLiteral("Unit test error message"), false);

    QVERIFY(!LogManager::get_log_file().isEmpty());
}

void TestCoreUtils::test_plugin_registry()
{
    const QStringList dlls = PluginRegistry::binary_names(QStringLiteral("PomodoroPlugin"));
    QVERIFY(dlls.contains(QStringLiteral("PomodoroPlugin.dll")));

    const QStringList candidates = PluginRegistry::candidate_paths(QStringLiteral("pomodoro"), QStringLiteral("PomodoroPlugin"));
    QVERIFY(!candidates.isEmpty());
    bool has_pomodoro_candidate = false;
    for (const QString &candidate : candidates) {
        if (candidate.contains(QStringLiteral("PomodoroPlugin.dll"))) {
            has_pomodoro_candidate = true;
            break;
        }
    }
    QVERIFY(has_pomodoro_candidate);
}

QTEST_MAIN(TestCoreUtils)
#include "test_core_utils.moc"
