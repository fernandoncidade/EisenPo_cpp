// SPDX-License-Identifier: AGPL-3.0-only
// SPDX-FileCopyrightText: 2025-2026 Fernando Nillsson Cidade
#include <QtTest>

#include <QAudioDevice>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QMediaDevices>
#include <QSqlDatabase>
#include <QTranslator>

#include "test_common.hpp"
#include "source/modules/agenda/agenda_plugin.hpp"
#include "source/modules/feynman/feynman_plugin.hpp"
#include "source/modules/gantt/gantt_plugin.hpp"
#include "source/modules/pomodoro/pomodoro_plugin.hpp"
#include "source/ui/ui_02_OpcoesSobre.hpp"

using namespace source::plugin;
using namespace eisenpo_tests;

class TestFrameworksIntegrity : public QObject {
    Q_OBJECT

private slots:
    void test_qt6_12_runtime_and_modules();
    void test_translations_and_assets_integrity();
    void test_licenses_and_removed_artifacts();
    void test_repository_docs_and_library_untouched();
    void test_inprocess_module_interfaces_contract();
};

void TestFrameworksIntegrity::test_qt6_12_runtime_and_modules()
{
    const QString qt_ver = QString::fromLatin1(qVersion());
    QVERIFY2(qt_ver.startsWith(QStringLiteral("6.12.")),
             qPrintable(QStringLiteral("Expected Qt 6.12.x, got %1").arg(qt_ver)));

    QVERIFY2(QSqlDatabase::isDriverAvailable(QStringLiteral("QSQLITE")),
             "QSQLITE driver must be available in Qt6::Sql runtime");

    const auto audio_outputs = QMediaDevices::audioOutputs();
    Q_UNUSED(audio_outputs);
}

void TestFrameworksIntegrity::test_translations_and_assets_integrity()
{
    ScopedCurrentDir cwd(source_path());

    const QString translations_dir = source_path(QStringLiteral("source/language/translations"));
    QVERIFY(QDir(translations_dir).exists());

    const QStringList required_qms = {
        QStringLiteral("eisenhower_organizer_pt_BR.qm"),
        QStringLiteral("eisenhower_organizer_en_US.qm"),
        QStringLiteral("pomodoro_pt_BR.qm"),
        QStringLiteral("pomodoro_en_US.qm"),
        QStringLiteral("feynman_pt_BR.qm"),
        QStringLiteral("feynman_en_US.qm"),
        QStringLiteral("agenda_pt_BR.qm"),
        QStringLiteral("agenda_en_US.qm"),
        QStringLiteral("languagegantt_pt_BR.qm"),
        QStringLiteral("languagegantt_en_US.qm"),
    };

    for (const QString &qm : required_qms) {
        QTranslator tr;
        QVERIFY2(tr.load(qm, translations_dir), qPrintable(QStringLiteral("Failed to load %1").arg(qm)));
    }

    QVERIFY(QFileInfo::exists(source_path(QStringLiteral("source/assets/eisenhower/icones/eisenpo.ico"))));
    QVERIFY(QFileInfo::exists(source_path(QStringLiteral("source/assets/eisenhower/icones/eisenpo.png"))));
    QVERIFY(QFileInfo::exists(source_path(QStringLiteral("source/assets/eisenhower/icones/calendar.png"))));

    const QStringList consolidated_assets{
        QStringLiteral("source/assets/eisenhower/ABOUT/ABOUT_pt_BR.txt"),
        QStringLiteral("source/assets/eisenhower/ABOUT/ABOUT_en_US.txt"),
        QStringLiteral("source/assets/eisenhower/ABOUT/ABOUT_EisenPo_pt_BR.txt"),
        QStringLiteral("source/assets/eisenhower/ABOUT/ABOUT_EisenPo_en_US.txt"),
        QStringLiteral("source/assets/eisenhower/ABOUT/History_APP_pt_BR.txt"),
        QStringLiteral("source/assets/eisenhower/ABOUT/History_APP_en_US.txt"),
        QStringLiteral("source/assets/eisenhower/ABOUT/ABOUT_plugin_pomodoro_pt_BR.txt"),
        QStringLiteral("source/assets/eisenhower/ABOUT/ABOUT_plugin_pomodoro_en_US.txt"),
        QStringLiteral("source/assets/eisenhower/ABOUT/ABOUT_plugin_feynman_pt_BR.txt"),
        QStringLiteral("source/assets/eisenhower/ABOUT/ABOUT_plugin_feynman_en_US.txt"),
        QStringLiteral("source/assets/eisenhower/ABOUT/ABOUT_plugin_agenda_pt_BR.txt"),
        QStringLiteral("source/assets/eisenhower/ABOUT/ABOUT_plugin_agenda_en_US.txt"),
        QStringLiteral("source/assets/eisenhower/ABOUT/ABOUT_plugin_gantt_pt_BR.txt"),
        QStringLiteral("source/assets/eisenhower/ABOUT/ABOUT_plugin_gantt_en_US.txt"),
        QStringLiteral("source/assets/eisenhower/CLC/CLC_pt_BR.txt"),
        QStringLiteral("source/assets/eisenhower/CLC/CLC_en_US.txt"),
        QStringLiteral("source/assets/eisenhower/COPYRIGHT/AVISO_DE_COPYRIGHT_E_SINAL_DISTINTIVO_pt_BR.txt"),
        QStringLiteral("source/assets/eisenhower/COPYRIGHT/COPYRIGHT_AND_DISTINCTIVE_SIGN_NOTICE_en_US.txt"),
        QStringLiteral("source/assets/eisenhower/EULA/EULA_pt_BR.txt"),
        QStringLiteral("source/assets/eisenhower/EULA/EULA_en_US.txt"),
        QStringLiteral("source/assets/eisenhower/NOTICES/NOTICE_pt_BR.txt"),
        QStringLiteral("source/assets/eisenhower/NOTICES/NOTICE_en_US.txt"),
        QStringLiteral("source/assets/eisenhower/PRIVACY_POLICY/Privacy_Policy_pt_BR.txt"),
        QStringLiteral("source/assets/eisenhower/PRIVACY_POLICY/Privacy_Policy_en_US.txt"),
    };

    const QStringList forbidden{
        QStringLiteral("F1FFF36E"),
        QStringLiteral("fernandoncidade.EisenPo"),
        QStringLiteral("9P289X0185C3"),
        QStringLiteral("9NN8Z5Z700TM"),
        QStringLiteral("9PJMT90R953K"),
    };

    for (const QString &asset : consolidated_assets) {
        const QString full_path = source_path(asset);
        QVERIFY2(QFileInfo::exists(full_path), qPrintable(QStringLiteral("Missing asset: %1").arg(asset)));
        const QString text = read_utf8_file(full_path);
        QVERIFY2(text.size() > 100, qPrintable(QStringLiteral("Asset unexpectedly small: %1").arg(asset)));
        for (const QString &bad : forbidden) {
            QVERIFY2(!text.contains(bad),
                     qPrintable(QStringLiteral("Forbidden string %1 in asset %2").arg(bad, asset)));
        }
    }
}

void TestFrameworksIntegrity::test_licenses_and_removed_artifacts()
{
    ScopedCurrentDir cwd(source_path());

    const QString root_license_path = source_path(QStringLiteral("LICENSE"));
    const QString bundled_agpl_path =
        source_path(QStringLiteral("source/assets/LICENSES/GNU AFFERO GENERAL PUBLIC LICENSE Version3.txt"));
    QVERIFY(QFileInfo::exists(root_license_path));
    QVERIFY(QFileInfo::exists(bundled_agpl_path));

    const QByteArray root_sha256 = sha256_file_hex(root_license_path);
    const QByteArray bundled_sha256 = sha256_file_hex(bundled_agpl_path);
    QVERIFY(!root_sha256.isEmpty());
    QCOMPARE(bundled_sha256, root_sha256);

    QVERIFY2(source::GerenciamentoUI::OpcoesSobre::SITE_LICENSES().contains(
                 QStringLiteral("GNU AFFERO GENERAL PUBLIC LICENSE Version3.txt")),
             "OpcoesSobre::SITE_LICENSES must list GNU AFFERO GENERAL PUBLIC LICENSE Version3.txt");

    const QStringList site_lines = source::GerenciamentoUI::OpcoesSobre::SITE_LICENSES().split(
        QLatin1Char('\n'), Qt::SkipEmptyParts);
    QVERIFY(!site_lines.isEmpty());
    for (const QString &line : site_lines) {
        const QStringList parts = line.split(QLatin1Char('|'));
        QVERIFY(parts.size() >= 3);
        const QString license_file = QStringLiteral("source/assets/LICENSES/") + parts.at(1).trimmed();
        QVERIFY2(QFileInfo::exists(source_path(license_file)),
                 qPrintable(QStringLiteral("SITE_LICENSES file missing on disk: %1").arg(license_file)));
    }

    const QStringList removed_files = {
        QStringLiteral("source/assets/LICENSES/LICENSE"),
        QStringLiteral("source/assets/LICENSES/GPL-3.0.txt"),
        QStringLiteral("source/assets/LICENSES/PYTHON SOFTWARE FOUNDATION LICENSE.txt"),
        QStringLiteral("source/assets/LICENSES/llama.cpp MIT License.txt"),
        QStringLiteral("source/assets/LICENSES/LLVM OpenMP License.txt"),
        QStringLiteral("source/assets/LICENSES/DirectXShaderCompiler License.txt"),
        QStringLiteral("source/assets/LICENSES/MS-Store-ADA-v8.9-FINAL-EN.pdf"),
        QStringLiteral("source/utils/TrialManager.hpp"),
        QStringLiteral("source/utils/TrialManager.cpp"),
    };
    for (const QString &obsolete : removed_files) {
        QVERIFY2(!QFileInfo::exists(source_path(obsolete)),
                 qPrintable(QStringLiteral("Removed artifact must not exist: %1").arg(obsolete)));
    }

    QVERIFY2(!QDir(source_path(QStringLiteral("mocks"))).exists(),
             "Removed mocks directory must not exist");
    QVERIFY2(!QDir(source_path(QStringLiteral("packaging"))).exists(),
             "Removed packaging directory must not exist");
}

void TestFrameworksIntegrity::test_repository_docs_and_library_untouched()
{
    const QStringList required_docs = {
        QStringLiteral("README.md"),
        QStringLiteral("OBSERVACAO.md"),
        QStringLiteral("MANUAL.md"),
        QStringLiteral("CODE_OF_CONDUCT.md"),
        QStringLiteral("CONTRIBUTING.md"),
        QStringLiteral("SECURITY.md"),
        QStringLiteral("docs/architecture.md"),
        QStringLiteral("docs/user-guide.md"),
        QStringLiteral("docs/compliance.md"),
        QStringLiteral("docs/licensing.md"),
        QStringLiteral("docs/privacy-policy.md"),
        QStringLiteral("docs/security-model.md"),
        QStringLiteral("docs/suggested-issues.md"),
        QStringLiteral("docs/technical-audit-and-roadmap.md"),
        QStringLiteral("docs/release-v2026.12.1.0.md"),
    };
    for (const QString &doc : required_docs) {
        const QString text = read_utf8_file(source_path(doc));
        QVERIFY2(text.size() > 200, qPrintable(QStringLiteral("Missing or empty documentation file: %1").arg(doc)));
    }

    const QStringList expected_library_files = {
        QStringLiteral("library/EisenPo.iss"),
        QStringLiteral("library/EisenPo_MinGW.iss"),
        QStringLiteral("library/EisenPo_MSVC.iss"),
        QStringLiteral("library/AppxManifest.xml"),
        QStringLiteral("library/limpar_artefatos_regeneraveis_qt.ps1"),
        QStringLiteral("library/MANUAL_TECNICO_CONFIGURACAO_AMBIENTE_CPP_QT6.txt"),
        QStringLiteral("library/EisenPo_cpp.txt"),
        QStringLiteral("library/04_Analise_Tecnico_Juridica_EisenPo_cpp.txt"),
    };
    for (const QString &lib_file : expected_library_files) {
        QVERIFY2(QFileInfo::exists(source_path(lib_file)),
                 qPrintable(QStringLiteral("Missing expected library file: %1").arg(lib_file)));
    }
}

void TestFrameworksIntegrity::test_inprocess_module_interfaces_contract()
{
    ScopedLocalAppData sandbox;
    QVERIFY(sandbox.is_valid());
    ScopedCurrentDir cwd(source_path());

    PomodoroPlugin pomodoro;
    FeynmanPlugin feynman;
    AgendaPlugin agenda;
    GanttPlugin gantt;

    QVERIFY(qobject_cast<IPomodoroPlugin *>(&pomodoro) != nullptr);
    QVERIFY(qobject_cast<IFeynmanPlugin *>(&feynman) != nullptr);
    QVERIFY(qobject_cast<IAgendaPlugin *>(&agenda) != nullptr);
    QVERIFY(qobject_cast<IGanttPlugin *>(&gantt) != nullptr);

    QCOMPARE(pomodoro.plugin_id(), QStringLiteral("pomodoro"));
    QCOMPARE(feynman.plugin_id(), QStringLiteral("feynman"));
    QCOMPARE(agenda.plugin_id(), QStringLiteral("agenda"));
    QCOMPARE(gantt.plugin_id(), QStringLiteral("gantt"));
}

QTEST_MAIN(TestFrameworksIntegrity)
#include "test_frameworks_integrity.moc"
