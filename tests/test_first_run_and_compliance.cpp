// SPDX-License-Identifier: AGPL-3.0-only
// SPDX-FileCopyrightText: 2025-2026 Fernando Nillsson Cidade
#include <QtTest>

#include <QApplication>
#include <QCheckBox>
#include <QComboBox>
#include <QDialog>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonDocument>
#include <QJsonObject>
#include <QPushButton>
#include <QTimer>

#include "test_common.hpp"
#include "source/language/tr_01_gerenciadorTraducao.hpp"
#include "source/ui/ui_17_FirstRunEulaDialog.hpp"
#include "source/utils/CaminhoPersistenteUtils.hpp"

using namespace source::GerenciamentoUI;
using namespace source::language;
using namespace eisenpo_tests;

class TestFirstRunAndCompliance : public QObject {
    Q_OBJECT

private slots:
    void test_skip_env_var_bypasses_dialog();
    void test_decline_terms_returns_false_without_saving();
    void test_accept_terms_saves_json_and_skips_second_run();
    void test_stale_or_corrupt_acceptance_reprompts();
};

void TestFirstRunAndCompliance::test_skip_env_var_bypasses_dialog()
{
    ScopedLocalAppData sandbox;
    QVERIFY(sandbox.is_valid());
    ScopedEnvVar skip_guard("EISENPO_SKIP_FIRST_RUN_TERMS", QByteArray("1"));
    ScopedCurrentDir cwd(source_path());

    GerenciadorTraducao tm;
    tm.definir_idioma(QStringLiteral("pt_BR"));
    QVERIFY(ensure_first_run_terms_accepted(&tm));
    QVERIFY(!QFileInfo::exists(QDir(source::utils::obter_caminho_persistente()).filePath(QStringLiteral("eula_acceptance.json"))));
}

void TestFirstRunAndCompliance::test_decline_terms_returns_false_without_saving()
{
    ScopedLocalAppData sandbox;
    QVERIFY(sandbox.is_valid());
    ScopedEnvVar skip_guard("EISENPO_SKIP_FIRST_RUN_TERMS", std::nullopt);
    ScopedCurrentDir cwd(source_path());

    GerenciadorTraducao tm;
    tm.definir_idioma(QStringLiteral("pt_BR"));

    bool saw_checkbox_unchecked = false;
    bool saw_accept_disabled = false;
    bool clicked_decline = false;
    int ticks = 0;

    QTimer driver;
    driver.setInterval(25);
    connect(&driver, &QTimer::timeout, &driver, [&]() {
        ++ticks;
        if (QWidget *modal = QApplication::activeModalWidget()) {
            if (auto *dlg = qobject_cast<QDialog *>(modal)) {
                auto *chk = dlg->findChild<QCheckBox *>();
                const QList<QPushButton *> buttons = dlg->findChildren<QPushButton *>();
                QPushButton *accept_btn = nullptr;
                QPushButton *decline_btn = nullptr;
                for (QPushButton *btn : buttons) {
                    if (btn->isDefault() || btn->text().contains(QStringLiteral("Aceitar"))
                        || btn->text().contains(QStringLiteral("Accept"))) {
                        accept_btn = btn;
                    } else if (btn->text().contains(QStringLiteral("Recusar"))
                               || btn->text().contains(QStringLiteral("Decline"))) {
                        decline_btn = btn;
                    }
                }
                if (chk != nullptr && accept_btn != nullptr && decline_btn != nullptr) {
                    saw_checkbox_unchecked = !chk->isChecked();
                    saw_accept_disabled = !accept_btn->isEnabled();
                    clicked_decline = true;
                    driver.stop();
                    decline_btn->click();
                    return;
                }
            }
        }
        if (ticks > 120) {
            driver.stop();
            if (QWidget *modal = QApplication::activeModalWidget()) {
                modal->close();
            }
        }
    });
    driver.start();

    const bool accepted = ensure_first_run_terms_accepted(&tm);
    driver.stop();

    QVERIFY(clicked_decline);
    QVERIFY(saw_checkbox_unchecked);
    QVERIFY(saw_accept_disabled);
    QVERIFY(!accepted);

    const QString json_path =
        QDir(source::utils::obter_caminho_persistente()).filePath(QStringLiteral("eula_acceptance.json"));
    QVERIFY(!QFileInfo::exists(json_path));
}

void TestFirstRunAndCompliance::test_accept_terms_saves_json_and_skips_second_run()
{
    ScopedLocalAppData sandbox;
    QVERIFY(sandbox.is_valid());
    ScopedEnvVar skip_guard("EISENPO_SKIP_FIRST_RUN_TERMS", std::nullopt);
    ScopedCurrentDir cwd(source_path());

    GerenciadorTraducao tm;
    tm.definir_idioma(QStringLiteral("pt_BR"));

    bool switched_to_english = false;
    bool accept_enabled_after_check = false;
    bool clicked_accept = false;
    int ticks = 0;

    QTimer driver;
    driver.setInterval(25);
    connect(&driver, &QTimer::timeout, &driver, [&]() {
        ++ticks;
        if (QWidget *modal = QApplication::activeModalWidget()) {
            if (auto *dlg = qobject_cast<QDialog *>(modal)) {
                auto *combo = dlg->findChild<QComboBox *>();
                auto *chk = dlg->findChild<QCheckBox *>();
                QPushButton *accept_btn = nullptr;
                for (QPushButton *btn : dlg->findChildren<QPushButton *>()) {
                    if (btn->isDefault() || btn->text().contains(QStringLiteral("Aceitar"))
                        || btn->text().contains(QStringLiteral("Accept"))) {
                        accept_btn = btn;
                        break;
                    }
                }
                if (combo != nullptr && chk != nullptr && accept_btn != nullptr) {
                    const int en_idx = combo->findData(QStringLiteral("en_US"));
                    if (en_idx >= 0) {
                        combo->setCurrentIndex(en_idx);
                        QCoreApplication::processEvents();
                        switched_to_english = accept_btn->text().contains(QStringLiteral("Accept"));
                    }
                    chk->setChecked(true);
                    QCoreApplication::processEvents();
                    accept_enabled_after_check = accept_btn->isEnabled();
                    clicked_accept = true;
                    driver.stop();
                    accept_btn->click();
                    return;
                }
            }
        }
        if (ticks > 120) {
            driver.stop();
            if (QWidget *modal = QApplication::activeModalWidget()) {
                modal->close();
            }
        }
    });
    driver.start();

    const bool accepted = ensure_first_run_terms_accepted(&tm);
    driver.stop();

    QVERIFY(clicked_accept);
    QVERIFY(switched_to_english);
    QVERIFY(accept_enabled_after_check);
    QVERIFY(accepted);

    const QString json_path =
        QDir(source::utils::obter_caminho_persistente()).filePath(QStringLiteral("eula_acceptance.json"));
    QVERIFY2(QFileInfo::exists(json_path), qPrintable(json_path));

    QFile file(json_path);
    QVERIFY(file.open(QIODevice::ReadOnly));
    const QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    QVERIFY(doc.isObject());
    const QJsonObject obj = doc.object();
    QCOMPARE(obj.value(QStringLiteral("accepted")).toBool(false), true);
    QCOMPARE(obj.value(QStringLiteral("version")).toString(), QStringLiteral("2026.12.1.0"));
    QCOMPARE(obj.value(QStringLiteral("terms_revision")).toString(), QStringLiteral("2026.12.1.0-v2"));
    QCOMPARE(obj.value(QStringLiteral("language")).toString(), QStringLiteral("en_US"));
#if defined(EISENPO_COMMUNITY_BUILD)
    QCOMPARE(obj.value(QStringLiteral("build_edition")).toString(), QStringLiteral("community_agpl_v3"));
#else
    QCOMPARE(obj.value(QStringLiteral("build_edition")).toString(), QStringLiteral("official"));
#endif

    // Second invocation must skip the dialog without opening any modal widget.
    bool second_run_opened_dialog = false;
    QTimer guard_timer;
    guard_timer.setInterval(20);
    connect(&guard_timer, &QTimer::timeout, &guard_timer, [&]() {
        if (QWidget *modal = QApplication::activeModalWidget()) {
            second_run_opened_dialog = true;
            modal->close();
        }
    });
    guard_timer.start();
    QVERIFY(ensure_first_run_terms_accepted(&tm));
    guard_timer.stop();
    QVERIFY(!second_run_opened_dialog);
}

void TestFirstRunAndCompliance::test_stale_or_corrupt_acceptance_reprompts()
{
    ScopedLocalAppData sandbox;
    QVERIFY(sandbox.is_valid());
    ScopedEnvVar skip_guard("EISENPO_SKIP_FIRST_RUN_TERMS", std::nullopt);
    ScopedCurrentDir cwd(source_path());

    const QString json_path =
        QDir(source::utils::obter_caminho_persistente()).filePath(QStringLiteral("eula_acceptance.json"));
    {
        QFile stale_file(json_path);
        QVERIFY(stale_file.open(QIODevice::WriteOnly | QIODevice::Truncate));
        stale_file.write(R"({"accepted":true,"terms_revision":"old-revision"})");
    }

    GerenciadorTraducao tm;
    tm.definir_idioma(QStringLiteral("pt_BR"));

    bool dialog_reprompted = false;
    int ticks = 0;
    QTimer driver;
    driver.setInterval(25);
    connect(&driver, &QTimer::timeout, &driver, [&]() {
        ++ticks;
        if (QWidget *modal = QApplication::activeModalWidget()) {
            if (auto *dlg = qobject_cast<QDialog *>(modal)) {
                dialog_reprompted = true;
                if (auto *chk = dlg->findChild<QCheckBox *>()) {
                    chk->setChecked(true);
                }
                for (QPushButton *btn : dlg->findChildren<QPushButton *>()) {
                    if (btn->isDefault() || btn->text().contains(QStringLiteral("Aceitar"))
                        || btn->text().contains(QStringLiteral("Accept"))) {
                        driver.stop();
                        btn->click();
                        return;
                    }
                }
            }
        }
        if (ticks > 120) {
            driver.stop();
            if (QWidget *modal = QApplication::activeModalWidget()) {
                modal->close();
            }
        }
    });
    driver.start();

    QVERIFY(ensure_first_run_terms_accepted(&tm));
    driver.stop();
    QVERIFY(dialog_reprompted);

    QFile refreshed(json_path);
    QVERIFY(refreshed.open(QIODevice::ReadOnly));
    const QJsonObject obj = QJsonDocument::fromJson(refreshed.readAll()).object();
    QCOMPARE(obj.value(QStringLiteral("terms_revision")).toString(), QStringLiteral("2026.12.1.0-v2"));
}

QTEST_MAIN(TestFirstRunAndCompliance)
#include "test_first_run_and_compliance.moc"
