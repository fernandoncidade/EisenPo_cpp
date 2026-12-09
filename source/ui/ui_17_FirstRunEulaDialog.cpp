// SPDX-License-Identifier: AGPL-3.0-only
#include "source/ui/ui_17_FirstRunEulaDialog.hpp"

#include <QCheckBox>
#include <QComboBox>
#include <QCoreApplication>
#include <QDateTime>
#include <QDialog>
#include <QDir>
#include <QEvent>
#include <QFile>
#include <QFileInfo>
#include <QFont>
#include <QFrame>
#include <QHBoxLayout>
#include <QIcon>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QPushButton>
#include <QSaveFile>
#include <QTabWidget>
#include <QTextBrowser>
#include <QVBoxLayout>

#include "source/language/tr_01_gerenciadorTraducao.hpp"
#include "source/ui/ui_02_OpcoesSobre.hpp"
#include "source/utils/AppConfig.hpp"
#include "source/utils/CaminhoPersistenteUtils.hpp"
#include "source/utils/IconUtils.hpp"
#include "source/utils/LogManager.hpp"

namespace source::GerenciamentoUI {
namespace {

constexpr const char *kAppVersion = "2026.12.1.0";
constexpr const char *kTermsRevision = "2026.12.1.0-v2";
constexpr const char *kAcceptanceFileName = "eula_acceptance.json";
constexpr const char *kSkipEnvVar = "EISENPO_SKIP_FIRST_RUN_TERMS";

bool is_community_edition()
{
#if defined(EISENPO_COMMUNITY_BUILD)
    return true;
#else
    return false;
#endif
}

QString acceptance_file_path()
{
    return QDir(source::utils::obter_caminho_persistente()).filePath(QString::fromLatin1(kAcceptanceFileName));
}

bool has_accepted_current_terms()
{
    if (qEnvironmentVariableIntValue(kSkipEnvVar) == 1) {
        return true;
    }

    const QString path = acceptance_file_path();
    if (!QFileInfo::exists(path)) {
        return false;
    }

    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        return false;
    }

    QJsonParseError parse_err;
    const QJsonDocument doc = QJsonDocument::fromJson(file.readAll(), &parse_err);
    if (parse_err.error != QJsonParseError::NoError || !doc.isObject()) {
        return false;
    }

    const QJsonObject obj = doc.object();
    return obj.value(QStringLiteral("accepted")).toBool(false)
           && obj.value(QStringLiteral("terms_revision")).toString() == QString::fromLatin1(kTermsRevision);
}

bool write_terms_acceptance(const QString &language_code)
{
    const QString path = acceptance_file_path();
    const QDir dir = QFileInfo(path).dir();
    if (!dir.exists() && !dir.mkpath(QStringLiteral("."))) {
        return false;
    }

    QJsonObject payload;
    payload.insert(QStringLiteral("accepted"), true);
    payload.insert(QStringLiteral("version"), QString::fromLatin1(kAppVersion));
    payload.insert(QStringLiteral("terms_revision"), QString::fromLatin1(kTermsRevision));
    payload.insert(QStringLiteral("accepted_at_utc"), QDateTime::currentDateTimeUtc().toString(Qt::ISODate));
    payload.insert(QStringLiteral("language"), language_code);
    payload.insert(QStringLiteral("build_edition"),
                   is_community_edition() ? QStringLiteral("community_agpl_v3") : QStringLiteral("official"));

    QSaveFile file(path);
    if (!file.open(QIODevice::WriteOnly)) {
        return false;
    }

    const QByteArray bytes = QJsonDocument(payload).toJson(QJsonDocument::Indented);
    if (file.write(bytes) != bytes.size()) {
        file.cancelWriting();
        return false;
    }
    return file.commit();
}

class FirstRunEulaDialog final : public QDialog {
public:
    explicit FirstRunEulaDialog(source::language::GerenciadorTraducao *translation_manager, QWidget *parent = nullptr)
        : QDialog(parent), translation_manager_(translation_manager)
    {
        setModal(true);
        setWindowModality(Qt::ApplicationModal);
        setMinimumSize(760, 580);
        resize(860, 660);

        const QString icon_path = source::utils::get_default_window_icon_path();
        if (!icon_path.isEmpty()) {
            setWindowIcon(QIcon(icon_path));
        }

        auto *root = new QVBoxLayout(this);
        root->setContentsMargins(16, 16, 16, 16);
        root->setSpacing(10);

        auto *top_row = new QHBoxLayout();
        title_label_ = new QLabel(this);
        QFont title_font = title_label_->font();
        title_font.setBold(true);
        title_font.setPointSize(title_font.pointSize() + 3);
        title_label_->setFont(title_font);
        title_label_->setWordWrap(true);
        top_row->addWidget(title_label_, 1);

        language_label_ = new QLabel(this);
        language_combo_ = new QComboBox(this);
        language_combo_->addItem(QStringLiteral("Português (Brasil)"), QStringLiteral("pt_BR"));
        language_combo_->addItem(QStringLiteral("English (US)"), QStringLiteral("en_US"));
        top_row->addWidget(language_label_);
        top_row->addWidget(language_combo_);
        root->addLayout(top_row);

        auto *summary_frame = new QFrame(this);
        summary_frame->setFrameShape(QFrame::StyledPanel);
        auto *summary_layout = new QVBoxLayout(summary_frame);
        summary_layout->setContentsMargins(10, 8, 10, 8);
        summary_label_ = new QLabel(summary_frame);
        summary_label_->setWordWrap(true);
        summary_label_->setTextFormat(Qt::RichText);
        summary_label_->setOpenExternalLinks(true);
        summary_layout->addWidget(summary_label_);
        root->addWidget(summary_frame);

        tabs_ = new QTabWidget(this);
        eula_browser_ = new QTextBrowser(tabs_);
        privacy_browser_ = new QTextBrowser(tabs_);
        notices_browser_ = new QTextBrowser(tabs_);
        for (QTextBrowser *browser : {eula_browser_, privacy_browser_, notices_browser_}) {
            browser->setReadOnly(true);
            browser->setOpenExternalLinks(false);
        }
        tabs_->addTab(eula_browser_, QString());
        tabs_->addTab(privacy_browser_, QString());
        tabs_->addTab(notices_browser_, QString());
        root->addWidget(tabs_, 1);

        confirm_checkbox_ = new QCheckBox(this);
        confirm_checkbox_->setChecked(false);
        root->addWidget(confirm_checkbox_);

        auto *buttons_row = new QHBoxLayout();
        buttons_row->addStretch(1);
        decline_button_ = new QPushButton(this);
        accept_button_ = new QPushButton(this);
        accept_button_->setEnabled(false);
        accept_button_->setDefault(true);
        buttons_row->addWidget(decline_button_);
        buttons_row->addWidget(accept_button_);
        root->addLayout(buttons_row);

        const QString initial_lang =
            translation_manager_ != nullptr ? translation_manager_->obter_idioma_atual() : QStringLiteral("pt_BR");
        const int lang_idx = language_combo_->findData(initial_lang);
        if (lang_idx >= 0) {
            language_combo_->setCurrentIndex(lang_idx);
        }

        connect(language_combo_, &QComboBox::currentIndexChanged, this, [this](int index) {
            const QString selected = language_combo_->itemData(index).toString();
            if (translation_manager_ != nullptr && !selected.isEmpty()) {
                translation_manager_->definir_idioma(selected);
            }
            retranslate_content(selected);
        });
        connect(confirm_checkbox_, &QCheckBox::toggled, accept_button_, &QPushButton::setEnabled);
        connect(accept_button_, &QPushButton::clicked, this, &QDialog::accept);
        connect(decline_button_, &QPushButton::clicked, this, &QDialog::reject);

        retranslate_content(current_language());
    }

    QString current_language() const
    {
        if (language_combo_ != nullptr && language_combo_->currentData().isValid()) {
            return language_combo_->currentData().toString();
        }
        return translation_manager_ != nullptr ? translation_manager_->obter_idioma_atual() : QStringLiteral("pt_BR");
    }

protected:
    void changeEvent(QEvent *event) override
    {
        if (event != nullptr && event->type() == QEvent::LanguageChange && !is_retranslating_) {
            retranslate_content(current_language());
        }
        QDialog::changeEvent(event);
    }

private:
    QString tr_key(const char *key, const QString &fallback, const QString &lang) const
    {
        if (translation_manager_ != nullptr && translation_manager_->obter_idioma_atual() == lang) {
            const QString translated = QCoreApplication::translate("InterfaceGrafica", key);
            if (!translated.isEmpty() && translated != QString::fromLatin1(key)) {
                return translated;
            }
        }
        return fallback;
    }

    void retranslate_content(const QString &lang)
    {
        is_retranslating_ = true;
        const bool pt = (lang == QStringLiteral("pt_BR"));
        const QString app_name = source::utils::AppConfig::app_display_name();

        if (pt) {
            setWindowTitle(
                tr_key("first_run_window_title",
                       QStringLiteral("%1 — Termos de Uso, Privacidade e Escopo Auxiliar"),
                       lang)
                    .arg(app_name));
            title_label_->setText(
                (is_community_edition()
                     ? tr_key("first_run_title_community",
                              QStringLiteral("%1 (Compilação Comunitária GNU AGPLv3) — Leia antes de continuar"),
                              lang)
                     : tr_key("first_run_title_official",
                              QStringLiteral("%1 — Termos de Licenciamento e Aviso de Privacidade"),
                              lang))
                    .arg(app_name));
            language_label_->setText(
                tr_key("first_run_language_label", QStringLiteral("Idioma:"), lang));
            summary_label_->setText(
                is_community_edition()
                    ? tr_key("first_run_summary_community",
                             QStringLiteral(
                                 "<p><b>Resumo Obrigatório (Compilação Comunitária):</b></p>"
                                 "<ul>"
                                 "<li><b>Licença de Código Aberto:</b> Compilação independente baseada no código-fonte público sob <b>GNU AGPLv3 (SPDX: AGPL-3.0-only)</b>, Qt 6.12.0 (LGPLv3) e FFmpeg (LGPLv2.1+). Este binário não é o pacote comercial pago oficial da Microsoft Store.</li>"
                                 "<li><b>Escopo Auxiliar (Gantt / BIM 4D / CPM):</b> Cálculos de Caminho Crítico (CPM/DAG), folgas e simulações 4D exigem verificação humana independente e <b>não substituem engenheiro ou arquiteto legalmente habilitado (ART/CREA ou RRT/CAU)</b>.</li>"
                                 "<li><b>Privacidade Local-First:</b> Dados do usuário permanecem estritamente offline em <code>%LOCALAPPDATA%\\EisenPo</code>, sem telemetria ou envio pela rede.</li>"
                                 "</ul>"),
                             lang)
                    : tr_key("first_run_summary_official",
                             QStringLiteral(
                                 "<p><b>Resumo Obrigatório antes do Uso:</b></p>"
                                 "<ul>"
                                 "<li><b>Licenciamento &amp; Substituição do SALT:</b> O pacote comercial oficial na Microsoft Store (edição paga) é regido pelo <b>EULA Oficial</b> do autor — que substitui o SALT (ADA Seção 4.i) e preserva direitos da <b>GNU LGPLv3 / LGPLv2.1+</b> (Qt 6.12.0 / FFmpeg) e o código-fonte público <b>AGPL-3.0-only</b>. Validade técnica de <b>12 meses</b> (Lei nº 9.609/1998).</li>"
                                 "<li><b>Escopo Auxiliar (CREA / CAU):</b> Ferramenta computacional auxiliar de produtividade e cronogramas. Cálculos CPM/BIM 4D exigem conferência independente e <b>não substituem engenheiro ou arquiteto habilitado (ART/CREA ou RRT/CAU)</b>.</li>"
                                 "<li><b>Privacidade e Salvaguarda do Consumidor:</b> Execução 100% local e offline em <code>%LOCALAPPDATA%\\EisenPo</code>, sem suporte técnico ou cobertura de privacidade pela Microsoft (Relatórios de Erro da Loja — <i>Error Reporting Data / App Analytics</i> — podem ser disponibilizados ao desenvolvedor caso diagnósticos do Windows estejam ativos — ADA Seção 9.b). Ficam integralmente preservados o foro do domicílio do consumidor (CDC Art. 101, I) e os direitos legais irrenunciáveis (CDC e Diretivas UE 2019/770, 2011/83/UE e 2024/2853 Art. 15).</li>"
                                 "</ul>"),
                             lang));
            tabs_->setTabText(
                0, tr_key("first_run_tab_eula", QStringLiteral("Contrato de Licença (EULA)"), lang));
            tabs_->setTabText(
                1, tr_key("first_run_tab_privacy", QStringLiteral("Política de Privacidade"), lang));
            tabs_->setTabText(
                2, tr_key("first_run_tab_notices", QStringLiteral("Avisos e Terceiros"), lang));
            confirm_checkbox_->setText(tr_key(
                "first_run_confirm_checkbox",
                QStringLiteral(
                    "Li e compreendi os Termos de Uso (EULA), a Política de Privacidade local e as limitações de escopo auxiliar (CREA/CAU)."),
                lang));
            accept_button_->setText(
                tr_key("first_run_accept_button", QStringLiteral("Aceitar e Continuar"), lang));
            decline_button_->setText(
                tr_key("first_run_decline_button", QStringLiteral("Recusar e Sair"), lang));
            eula_browser_->setPlainText(OpcoesSobre::LICENSE_TEXT_PT_BR(true, true, true, true));
            privacy_browser_->setPlainText(OpcoesSobre::Privacy_Policy_pt_BR(true, true, true, true));
            notices_browser_->setPlainText(OpcoesSobre::NOTICE_TEXT_PT_BR(true, true, true, true));
        } else {
            setWindowTitle(
                tr_key("first_run_window_title",
                       QStringLiteral("%1 — Terms of Use, Privacy & Auxiliary Scope"),
                       lang)
                    .arg(app_name));
            title_label_->setText(
                (is_community_edition()
                     ? tr_key("first_run_title_community",
                              QStringLiteral("%1 (Community Build — GNU AGPLv3) — Please read before continuing"),
                              lang)
                     : tr_key("first_run_title_official",
                              QStringLiteral("%1 — Licensing Terms & Privacy Notice"),
                              lang))
                    .arg(app_name));
            language_label_->setText(
                tr_key("first_run_language_label", QStringLiteral("Language:"), lang));
            summary_label_->setText(
                is_community_edition()
                    ? tr_key("first_run_summary_community",
                             QStringLiteral(
                                 "<p><b>Mandatory Summary (Community Build):</b></p>"
                                 "<ul>"
                                 "<li><b>Open-Source License:</b> Independent build from public source code under <b>GNU AGPLv3 (SPDX: AGPL-3.0-only)</b>, Qt 6.12.0 (LGPLv3), and FFmpeg (LGPLv2.1+). This binary is not the official paid commercial Microsoft Store package.</li>"
                                 "<li><b>Auxiliary Scope (Gantt / 4D BIM / CPM):</b> Critical Path Method (CPM/DAG) outputs, floats, and 4D simulations require independent human verification and <b>do not replace a legally licensed engineer or architect (ART/CREA or RRT/CAU)</b>.</li>"
                                 "<li><b>Local-First Privacy:</b> User records stay strictly offline inside <code>%LOCALAPPDATA%\\EisenPo</code> with zero telemetry or network transmission.</li>"
                                 "</ul>"),
                             lang)
                    : tr_key("first_run_summary_official",
                             QStringLiteral(
                                 "<p><b>Required Pre-Use Summary:</b></p>"
                                 "<ul>"
                                 "<li><b>Licensing &amp; SALT Supersession:</b> The official commercial Microsoft Store package (paid edition) is governed by the author's <b>Official EULA</b> — superseding Microsoft SALT (ADA Section 4.i) while preserving <b>GNU LGPLv3 / LGPLv2.1+</b> rights (Qt 6.12.0 / FFmpeg) and public <b>AGPL-3.0-only</b> source code. Technical validity term: <b>12 months</b> (Brazilian Law No. 9.609/1998).</li>"
                                 "<li><b>Auxiliary Scope (CREA / CAU):</b> Auxiliary computational productivity and scheduling tool. CPM/4D BIM outputs require independent review and <b>do not replace a licensed engineer or architect (ART/CREA or RRT/CAU)</b>.</li>"
                                 "<li><b>Privacy &amp; Consumer Safeguard:</b> 100% local and offline execution under <code>%LOCALAPPDATA%\\EisenPo</code> with no Microsoft technical support or privacy coverage (Store Error Reporting Data / App Analytics may be available to the developer if Windows diagnostics are enabled — ADA Section 9.b). The consumer's domicile venue (CDC Art. 101, I) and non-waivable statutory rights (CDC and EU Directives 2019/770, 2011/83/EU, and 2024/2853 Art. 15) remain fully preserved.</li>"
                                 "</ul>"),
                             lang));
            tabs_->setTabText(
                0, tr_key("first_run_tab_eula", QStringLiteral("License Agreement (EULA)"), lang));
            tabs_->setTabText(
                1, tr_key("first_run_tab_privacy", QStringLiteral("Privacy Policy"), lang));
            tabs_->setTabText(
                2, tr_key("first_run_tab_notices", QStringLiteral("Notices & Third Parties"), lang));
            confirm_checkbox_->setText(tr_key(
                "first_run_confirm_checkbox",
                QStringLiteral(
                    "I have read and understood the Terms of Use (EULA), the local Privacy Policy, and the auxiliary scope disclaimers (CREA/CAU)."),
                lang));
            accept_button_->setText(
                tr_key("first_run_accept_button", QStringLiteral("Accept and Continue"), lang));
            decline_button_->setText(
                tr_key("first_run_decline_button", QStringLiteral("Decline and Exit"), lang));
            eula_browser_->setPlainText(OpcoesSobre::LICENSE_TEXT_EN_US(true, true, true, true));
            privacy_browser_->setPlainText(OpcoesSobre::Privacy_Policy_en_US(true, true, true, true));
            notices_browser_->setPlainText(OpcoesSobre::NOTICE_TEXT_EN_US(true, true, true, true));
        }
        is_retranslating_ = false;
    }

    bool is_retranslating_ = false;

    source::language::GerenciadorTraducao *translation_manager_ = nullptr;
    QLabel *title_label_ = nullptr;
    QLabel *language_label_ = nullptr;
    QComboBox *language_combo_ = nullptr;
    QLabel *summary_label_ = nullptr;
    QTabWidget *tabs_ = nullptr;
    QTextBrowser *eula_browser_ = nullptr;
    QTextBrowser *privacy_browser_ = nullptr;
    QTextBrowser *notices_browser_ = nullptr;
    QCheckBox *confirm_checkbox_ = nullptr;
    QPushButton *accept_button_ = nullptr;
    QPushButton *decline_button_ = nullptr;
};

}  // namespace

bool ensure_first_run_terms_accepted(source::language::GerenciadorTraducao *translation_manager, QWidget *parent)
{
    if (has_accepted_current_terms()) {
        return true;
    }

    FirstRunEulaDialog dialog(translation_manager, parent);
    if (dialog.exec() != QDialog::Accepted) {
        return false;
    }

    if (!write_terms_acceptance(dialog.current_language())) {
        source::utils::LogManager::get_logger()->warning(
            QStringLiteral("Não foi possível persistir eula_acceptance.json localmente."));
    }
    return true;
}

}  // namespace source::GerenciamentoUI
