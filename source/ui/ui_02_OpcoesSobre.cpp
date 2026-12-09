// SPDX-License-Identifier: AGPL-3.0-only
#include "source/ui/ui_02_OpcoesSobre.hpp"

#include <QCoreApplication>
#include <QString>

#include "source/utils/ApplicationPathUtils.hpp"
#include "source/utils/LogManager.hpp"

namespace source::GerenciamentoUI {
namespace {

source::utils::LogManager *logger()
{
    return source::utils::LogManager::get_logger();
}

enum class CommunityDocKind {
    LicenseEula,
    ContractClc,
    CopyrightNotice,
    ThirdPartyNotices,
    PrivacyPolicy,
};

constexpr bool is_community_build()
{
#if defined(EISENPO_COMMUNITY_BUILD)
    return true;
#else
    return false;
#endif
}

QString community_fallback_text(CommunityDocKind kind, bool pt_br)
{
    if (pt_br) {
        switch (kind) {
            case CommunityDocKind::LicenseEula:
                return QStringLiteral(
                    "COMPILAÇÃO COMUNITÁRIA / INDEPENDENTE — EisenPo (GNU AGPLv3)\n"
                    "Identificador SPDX: AGPL-3.0-only\n\n"
                    "Este binário foi compilado a partir do código-fonte público do EisenPo sem os ativos "
                    "institucionais oficiais do autor na Microsoft Store.\n\n"
                    "1. Licença do Código-Fonte: Todo o código-fonte associado é regido exclusivamente pela "
                    "GNU Affero General Public License v3 (GNU AGPLv3, SPDX: AGPL-3.0-only). Consulte a aba "
                    "de licenças ou LICENSES/GNU AFFERO GENERAL PUBLIC LICENSE Version3.txt para o texto integral.\n"
                    "2. Bibliotecas de Terceiros: Qt 6.12.0 (GNU LGPLv3), FFmpeg-n9.0.1 (GNU LGPLv2.1+) e "
                    "SQLite (Domínio Público).\n"
                    "3. Escopo Auxiliar (CREA/CAU): Ferramenta auxiliar de produtividade e planejamento de cronogramas; "
                    "cálculos CPM/BIM 4D exigem conferência independente e não substituem engenheiro ou "
                    "arquiteto legalmente habilitado (ART/CREA ou RRT/CAU).\n"
                    "4. Responsabilidade do Distribuidor Independente: O mantenedor desta compilação comunitária "
                    "responde integralmente por sua distribuição, nos termos da GNU AGPLv3 e da legislação aplicável.");
            case CommunityDocKind::ContractClc:
                return QStringLiteral(
                    "ESCLARECIMENTO DE LICENCIAMENTO DA COMPILAÇÃO COMUNITÁRIA — EisenPo\n\n"
                    "Esta compilação comunitária independente não corresponde ao pacote binário comercial oficial "
                    "pago do autor na Microsoft Store. O código-fonte público é licenciado exclusivamente sob GNU AGPLv3 "
                    "(SPDX: AGPL-3.0-only), preservando a proteção ao sinal distintivo \"EisenPo\" sob a Seção 7(e) da "
                    "AGPLv3 e o Art. 195 da Lei brasileira nº 9.279/1996 (LPI).");
            case CommunityDocKind::CopyrightNotice:
                return QStringLiteral(
                    "AVISO DE DIREITOS AUTORAIS (COMPILAÇÃO COMUNITÁRIA) — EisenPo\n\n"
                    "Copyright (C) 2025-2026 Fernando Nillsson Cidade (autor original do código-fonte público sob "
                    "GNU AGPLv3 / SPDX: AGPL-3.0-only).\n"
                    "Textos institucionais de conformidade, manuais técnicos e identidade visual oficiais "
                    "permanecem reservados ao titular dos direitos autorais e estão excluídos desta compilação "
                    "comunitária independente.");
            case CommunityDocKind::ThirdPartyNotices:
                return QStringLiteral(
                    "AVISOS DE TERCEIROS (COMPILAÇÃO COMUNITÁRIA) — EisenPo\n\n"
                    "- Código-fonte público: GNU AGPLv3 (SPDX: AGPL-3.0-only);\n"
                    "- Qt 6.12.0: GNU LGPLv3 (bibliotecas compartilhadas substituíveis/relinkáveis);\n"
                    "- FFmpeg-n9.0.1: GNU LGPLv2.1 ou posterior;\n"
                    "- SQLite: Domínio Público / SQLite Blessing;\n"
                    "- Execução 100% local e offline armazenando arquivos do usuário em %LOCALAPPDATA%\\EisenPo.");
            case CommunityDocKind::PrivacyPolicy:
                return QStringLiteral(
                    "POLÍTICA DE PRIVACIDADE LOCAL (COMPILAÇÃO COMUNITÁRIA) — EisenPo\n\n"
                    "O aplicativo executa estritamente offline em sua máquina local, gravando dados do usuário apenas "
                    "no diretório local %LOCALAPPDATA%\\EisenPo (tarefas.json, eula_acceptance.json, listas.db, "
                    "eisenpo_gantt.db e logs locais). O distribuidor desta compilação comunitária é responsável por "
                    "suas próprias declarações de privacidade e conformidade.");
        }
    }

    switch (kind) {
        case CommunityDocKind::LicenseEula:
            return QStringLiteral(
                "INDEPENDENT / COMMUNITY BUILD — EisenPo (GNU AGPLv3)\n"
                "SPDX Identifier: AGPL-3.0-only\n\n"
                "This binary was compiled from the public EisenPo source code without the author's official "
                "Microsoft Store institutional assets.\n\n"
                "1. Source License: All associated source code is governed solely by the GNU Affero General "
                "Public License v3 (GNU AGPLv3, SPDX: AGPL-3.0-only). Refer to the licenses tab or LICENSES/GNU "
                "AFFERO GENERAL PUBLIC LICENSE Version3.txt for the verbatim license text.\n"
                "2. Third-Party Libraries: Qt 6.12.0 (GNU LGPLv3), FFmpeg-n9.0.1 (GNU LGPLv2.1+), and SQLite "
                "(Public Domain).\n"
                "3. Auxiliary Scope (CREA/CAU): Auxiliary productivity and schedule-planning tool; CPM/4D BIM "
                "outputs require independent verification and do not replace a legally licensed engineer or "
                "architect (ART/CREA or RRT/CAU).\n"
                "4. Independent Distributor Responsibility: The maintainer of this community build is entirely "
                "responsible for its distribution under GNU AGPLv3 and applicable law.");
        case CommunityDocKind::ContractClc:
            return QStringLiteral(
                "COMMUNITY BUILD LICENSING NOTICE — EisenPo\n\n"
                "This independent community build is not the author's official paid commercial Microsoft Store binary "
                "package. Public source code is governed solely by GNU AGPLv3 (SPDX: AGPL-3.0-only), preserving "
                "distinctive sign protection for \"EisenPo\" under AGPLv3 Section 7(e) and Art. 195 of Brazilian "
                "Law No. 9.279/1996 (LPI).");
        case CommunityDocKind::CopyrightNotice:
            return QStringLiteral(
                "COPYRIGHT NOTICE (COMMUNITY BUILD) — EisenPo\n\n"
                "Copyright (C) 2025-2026 Fernando Nillsson Cidade (original author of the public source code "
                "under GNU AGPLv3 / SPDX: AGPL-3.0-only).\n"
                "Official institutional compliance texts, technical manuals, and branding remain reserved to the "
                "copyright holder and are excluded from this independent community build.");
        case CommunityDocKind::ThirdPartyNotices:
            return QStringLiteral(
                "THIRD-PARTY NOTICES (COMMUNITY BUILD) — EisenPo\n\n"
                "- Public source code: GNU AGPLv3 (SPDX: AGPL-3.0-only);\n"
                "- Qt 6.12.0: GNU LGPLv3 (replaceable/relinkable shared libraries);\n"
                "- FFmpeg-n9.0.1: GNU LGPLv2.1 or later;\n"
                "- SQLite: Public Domain / SQLite Blessing;\n"
                "- 100% local offline execution storing user files under %LOCALAPPDATA%\\EisenPo.");
        case CommunityDocKind::PrivacyPolicy:
            return QStringLiteral(
                "LOCAL PRIVACY POLICY (COMMUNITY BUILD) — EisenPo\n\n"
                "The application runs strictly offline on your local machine, storing user data only inside "
                "the local directory %LOCALAPPDATA%\\EisenPo (tarefas.json, eula_acceptance.json, listas.db, "
                "eisenpo_gantt.db, and local logs). The distributor of this community build is responsible for its "
                "own privacy policy and compliance.");
    }
    return {};
}

QString load_text(const QString &filename, const QString &folder)
{
    try {
        return source::utils::load_text_file(filename, folder);
    } catch (...) {
        logger()->error(QStringLiteral("Erro ao carregar arquivo de licença: %1").arg(filename));
        return QString();
    }
}

QString filter_plugin_sections(const QString &text,
                               bool include_pomodoro_plugin,
                               bool include_feynman_plugin,
                               bool include_agenda_plugin = false,
                               bool include_gantt_plugin = false)
{
    const QStringList lines = text.split(QLatin1Char('\n'));

    QStringList filtered_lines;
    filtered_lines.reserve(lines.size());

    bool inside_pomodoro_block = false;
    bool inside_feynman_block = false;
    bool inside_agenda_block = false;
    bool inside_gantt_block = false;
    for (const QString &line : lines) {
        const QString trimmed = line.trimmed();
        if (trimmed == QStringLiteral("[[POMODORO_PLUGIN_BEGIN]]")) {
            inside_pomodoro_block = true;
            continue;
        }
        if (trimmed == QStringLiteral("[[POMODORO_PLUGIN_END]]")) {
            inside_pomodoro_block = false;
            continue;
        }
        if (trimmed == QStringLiteral("[[FEYNMAN_PLUGIN_BEGIN]]")) {
            inside_feynman_block = true;
            continue;
        }
        if (trimmed == QStringLiteral("[[FEYNMAN_PLUGIN_END]]")) {
            inside_feynman_block = false;
            continue;
        }
        if (trimmed == QStringLiteral("[[AGENDA_PLUGIN_BEGIN]]")) {
            inside_agenda_block = true;
            continue;
        }
        if (trimmed == QStringLiteral("[[AGENDA_PLUGIN_END]]")) {
            inside_agenda_block = false;
            continue;
        }
        if (trimmed == QStringLiteral("[[GANTT_PLUGIN_BEGIN]]")) {
            inside_gantt_block = true;
            continue;
        }
        if (trimmed == QStringLiteral("[[GANTT_PLUGIN_END]]")) {
            inside_gantt_block = false;
            continue;
        }
        if ((!inside_pomodoro_block || include_pomodoro_plugin)
            && (!inside_feynman_block || include_feynman_plugin)
            && (!inside_agenda_block || include_agenda_plugin)
            && (!inside_gantt_block || include_gantt_plugin)) {
            filtered_lines.append(line);
        }
    }

    return filtered_lines.join(QLatin1Char('\n')).trimmed();
}

QString load_text(const QString &filename,
                  const QString &folder,
                  bool include_pomodoro_plugin,
                  bool include_feynman_plugin,
                  bool include_agenda_plugin = false,
                  bool include_gantt_plugin = false)
{
    return filter_plugin_sections(load_text(filename, folder),
                                  include_pomodoro_plugin,
                                  include_feynman_plugin,
                                  include_agenda_plugin,
                                  include_gantt_plugin);
}

QString load_official_or_community(const QString &filename,
                                   const QString &folder,
                                   CommunityDocKind fallback_kind,
                                   bool pt_br,
                                   bool include_pomodoro_plugin,
                                   bool include_feynman_plugin,
                                   bool include_agenda_plugin,
                                   bool include_gantt_plugin)
{
    if (is_community_build()) {
        return community_fallback_text(fallback_kind, pt_br);
    }

    const QString text = load_text(filename,
                                   folder,
                                   include_pomodoro_plugin,
                                   include_feynman_plugin,
                                   include_agenda_plugin,
                                   include_gantt_plugin);
    if (!text.trimmed().isEmpty()) {
        return text;
    }
    return community_fallback_text(fallback_kind, pt_br);
}

void append_documento(QVector<DocumentoSobre> &documentos,
                      const QString &titulo,
                      const QString &filename,
                      const QString &folder,
                      bool include_pomodoro_plugin,
                      bool include_feynman_plugin,
                      bool include_agenda_plugin,
                      bool include_gantt_plugin)
{
    const QString texto = load_text(filename,
                                    folder,
                                    include_pomodoro_plugin,
                                    include_feynman_plugin,
                                    include_agenda_plugin,
                                    include_gantt_plugin);
    if (!texto.trimmed().isEmpty()) {
        documentos.append({titulo, texto});
    }
}

QString document_title(const QString &prefix, const QString &title)
{
    return prefix.isEmpty() ? title : QStringLiteral("%1 - %2").arg(prefix, title);
}

QString translated_label(const QString &key, const QString &fallback)
{
    QString value = QCoreApplication::translate("App", key.toUtf8().constData());
    if (!value.isEmpty() && value != key) {
        return value;
    }
    value = QCoreApplication::translate("InterfaceGrafica", key.toUtf8().constData());
    return (!value.isEmpty() && value != key) ? value : fallback;
}

QString general_tab_title()
{
    return translated_label(QStringLiteral("about_tab_general"), QStringLiteral("Geral"));
}

QString parent_app_tab_title()
{
    return translated_label(QStringLiteral("about_tab_eisenhower"), QStringLiteral("Matriz Eisenhower"));
}

QString pomodoro_tab_title()
{
    return translated_label(QStringLiteral("about_tab_pomodoro"), QStringLiteral("Pomodoro"));
}

QString feynman_tab_title()
{
    return translated_label(QStringLiteral("about_tab_feynman"), QStringLiteral("Feynman"));
}

QString agenda_tab_title()
{
    return translated_label(QStringLiteral("about_tab_agenda"), QStringLiteral("Registro de Atividades"));
}

QString gantt_tab_title()
{
    return translated_label(QStringLiteral("about_tab_gantt"), QStringLiteral("Gantt & BIM 4D"));
}

void append_about_document_set(QVector<DocumentoSobre> &documentos,
                               const QString &title_prefix,
                               const QString &general_title,
                               const QString &parent_title,
                               const QString &pomodoro_title,
                               const QString &feynman_title,
                               const QString &agenda_title,
                               const QString &gantt_title,
                               const QString &general_filename,
                               const QString &parent_filename,
                               const QString &pomodoro_filename,
                               const QString &feynman_filename,
                               const QString &agenda_filename,
                               const QString &gantt_filename,
                               const QString &folder,
                               bool include_pomodoro_plugin,
                               bool include_feynman_plugin,
                               bool include_agenda_plugin,
                               bool include_gantt_plugin)
{
    if (is_community_build()) {
        return;
    }

    append_documento(documentos,
                     document_title(title_prefix, general_title),
                     general_filename,
                     folder,
                     include_pomodoro_plugin,
                     include_feynman_plugin,
                     include_agenda_plugin,
                     include_gantt_plugin);
    append_documento(documentos,
                     document_title(title_prefix, parent_title),
                     parent_filename,
                     folder,
                     include_pomodoro_plugin,
                     include_feynman_plugin,
                     include_agenda_plugin,
                     include_gantt_plugin);
    if (include_pomodoro_plugin) {
        append_documento(documentos,
                         document_title(title_prefix, pomodoro_title),
                         pomodoro_filename,
                         folder,
                         include_pomodoro_plugin,
                         include_feynman_plugin,
                         include_agenda_plugin,
                         include_gantt_plugin);
    }
    if (include_feynman_plugin) {
        append_documento(documentos,
                         document_title(title_prefix, feynman_title),
                         feynman_filename,
                         folder,
                         include_pomodoro_plugin,
                         include_feynman_plugin,
                         include_agenda_plugin,
                         include_gantt_plugin);
    }
    if (include_agenda_plugin) {
        append_documento(documentos,
                         document_title(title_prefix, agenda_title),
                         agenda_filename,
                         folder,
                         include_pomodoro_plugin,
                         include_feynman_plugin,
                         include_agenda_plugin,
                         include_gantt_plugin);
    }
    if (include_gantt_plugin) {
        append_documento(documentos,
                         document_title(title_prefix, gantt_title),
                         gantt_filename,
                         folder,
                         include_pomodoro_plugin,
                         include_feynman_plugin,
                         include_agenda_plugin,
                         include_gantt_plugin);
    }
}

}  // namespace

const QString &OpcoesSobre::SITE_LICENSES()
{
    static const QString value = QStringLiteral(
        "GNU Affero General Public License, Version 3|GNU AFFERO GENERAL PUBLIC LICENSE Version3.txt|https://www.gnu.org/licenses/agpl-3.0.html\n"
        "GNU General Public License, Version 3|GNU GENERAL PUBLIC LICENSE Version 3.txt|https://www.gnu.org/licenses/gpl-3.0.html\n"
        "GNU Lesser General Public License, Version 3|GNU LESSER GENERAL PUBLIC LICENSE Version 3.txt|https://www.gnu.org/licenses/lgpl-3.0.html\n"
        "GNU Lesser General Public License, Version 2.1|GNU LESSER GENERAL PUBLIC LICENSE Version 2.1.txt|https://www.gnu.org/licenses/old-licenses/lgpl-2.1.html\n"
        "GCC Runtime Library Exception, Version 3.1|GCC Runtime Library Exception 3.1.txt|https://www.gnu.org/licenses/gcc-exception-3.1.html\n"
        "BSD 2-Clause License|BSD License Clause-2.txt|https://opensource.org/licenses/BSD-2-Clause\n"
        "BSD 3-Clause License|BSD License Clause-3.txt|https://opensource.org/licenses/BSD-3-Clause\n"
        "Apache License, Version 2.0|Apache License Version 2.0.txt|https://www.apache.org/licenses/LICENSE-2.0\n"
        "MIT License|MIT License.txt|https://opensource.org/licenses/MIT\n"
        "ISC License|ISC LICENSE.txt|https://opensource.org/license/isc-license-txt\n"
        "FFmpeg LGPL Build Configuration and Legal Checklist|FFmpeg_LGPL_BUILD_CONFIGURATION.txt|https://ffmpeg.org/legal.html\n"
        "MinGW-w64 Runtime License|MinGW-w64 Runtime License.txt|https://raw.githubusercontent.com/mingw-w64/mingw-w64/master/COPYING.MinGW-w64-runtime/COPYING.MinGW-w64-runtime.txt\n"
        "SQLite Blessing / Public Domain Dedication|SQLite Blessing.txt|https://www.sqlite.org/copyright.html\n"
        "Zlib License|Zlib License.txt|https://zlib.net/zlib_license.html\n"
        "Microsoft Visual Studio Redistributable Runtime Notice|Microsoft Redistributable Runtime Notice.txt|https://learn.microsoft.com/visualstudio/releases/2022/redistribution\n"
        "Third-Party Component Notices|THIRD_PARTY_COMPONENT_NOTICES.txt|https://github.com/fernandoncidade/EisenPo_cpp\n"
        "Open-Source Corresponding Source Offer (pt-BR)|OPEN_SOURCE_SOURCE_OFFER_pt_BR.txt|https://github.com/fernandoncidade/EisenPo_cpp\n"
        "Open-Source Corresponding Source Offer (en-US)|OPEN_SOURCE_SOURCE_OFFER_en_US.txt|https://github.com/fernandoncidade/EisenPo_cpp\n");
    return value;
}

QString OpcoesSobre::LICENSE_TEXT_PT_BR(bool include_pomodoro_plugin,
                                        bool include_feynman_plugin,
                                        bool include_agenda_plugin,
                                        bool include_gantt_plugin)
{
    return load_official_or_community(QStringLiteral("EULA_pt_BR.txt"),
                                      QStringLiteral("EULA"),
                                      CommunityDocKind::LicenseEula,
                                      true,
                                      include_pomodoro_plugin,
                                      include_feynman_plugin,
                                      include_agenda_plugin,
                                      include_gantt_plugin);
}

QString OpcoesSobre::LICENSE_TEXT_EN_US(bool include_pomodoro_plugin,
                                        bool include_feynman_plugin,
                                        bool include_agenda_plugin,
                                        bool include_gantt_plugin)
{
    return load_official_or_community(QStringLiteral("EULA_en_US.txt"),
                                      QStringLiteral("EULA"),
                                      CommunityDocKind::LicenseEula,
                                      false,
                                      include_pomodoro_plugin,
                                      include_feynman_plugin,
                                      include_agenda_plugin,
                                      include_gantt_plugin);
}

QString OpcoesSobre::NOTICE_TEXT_PT_BR(bool include_pomodoro_plugin,
                                       bool include_feynman_plugin,
                                       bool include_agenda_plugin,
                                       bool include_gantt_plugin)
{
    return load_official_or_community(QStringLiteral("NOTICE_pt_BR.txt"),
                                      QStringLiteral("NOTICES"),
                                      CommunityDocKind::ThirdPartyNotices,
                                      true,
                                      include_pomodoro_plugin,
                                      include_feynman_plugin,
                                      include_agenda_plugin,
                                      include_gantt_plugin);
}

QString OpcoesSobre::NOTICE_TEXT_EN_US(bool include_pomodoro_plugin,
                                       bool include_feynman_plugin,
                                       bool include_agenda_plugin,
                                       bool include_gantt_plugin)
{
    return load_official_or_community(QStringLiteral("NOTICE_en_US.txt"),
                                      QStringLiteral("NOTICES"),
                                      CommunityDocKind::ThirdPartyNotices,
                                      false,
                                      include_pomodoro_plugin,
                                      include_feynman_plugin,
                                      include_agenda_plugin,
                                      include_gantt_plugin);
}

QString OpcoesSobre::ABOUT_TEXT_PT_BR(bool include_pomodoro_plugin,
                                      bool include_feynman_plugin,
                                      bool include_agenda_plugin,
                                      bool include_gantt_plugin)
{
    if (is_community_build()) {
        return community_fallback_text(CommunityDocKind::ThirdPartyNotices, true);
    }
    const QString text = load_text(QStringLiteral("ABOUT_pt_BR.txt"),
                                   QStringLiteral("ABOUT"),
                                   include_pomodoro_plugin,
                                   include_feynman_plugin,
                                   include_agenda_plugin,
                                   include_gantt_plugin);
    return !text.trimmed().isEmpty() ? text : community_fallback_text(CommunityDocKind::ThirdPartyNotices, true);
}

QString OpcoesSobre::ABOUT_TEXT_EN_US(bool include_pomodoro_plugin,
                                      bool include_feynman_plugin,
                                      bool include_agenda_plugin,
                                      bool include_gantt_plugin)
{
    if (is_community_build()) {
        return community_fallback_text(CommunityDocKind::ThirdPartyNotices, false);
    }
    const QString text = load_text(QStringLiteral("ABOUT_en_US.txt"),
                                   QStringLiteral("ABOUT"),
                                   include_pomodoro_plugin,
                                   include_feynman_plugin,
                                   include_agenda_plugin,
                                   include_gantt_plugin);
    return !text.trimmed().isEmpty() ? text : community_fallback_text(CommunityDocKind::ThirdPartyNotices, false);
}

QVector<DocumentoSobre> OpcoesSobre::About_Documents_pt_BR(bool include_pomodoro_plugin,
                                                           bool include_feynman_plugin,
                                                           bool include_agenda_plugin,
                                                           bool include_modelo_plugin,
                                                           bool include_gantt_plugin)
{
    Q_UNUSED(include_modelo_plugin);
    QVector<DocumentoSobre> documentos;
    append_about_document_set(documentos,
                              QString(),
                              general_tab_title(),
                              parent_app_tab_title(),
                              pomodoro_tab_title(),
                              feynman_tab_title(),
                              agenda_tab_title(),
                              gantt_tab_title(),
                              QStringLiteral("ABOUT_pt_BR.txt"),
                              QStringLiteral("ABOUT_EisenPo_pt_BR.txt"),
                              QStringLiteral("ABOUT_plugin_pomodoro_pt_BR.txt"),
                              QStringLiteral("ABOUT_plugin_feynman_pt_BR.txt"),
                              QStringLiteral("ABOUT_plugin_agenda_pt_BR.txt"),
                              QStringLiteral("ABOUT_plugin_gantt_pt_BR.txt"),
                              QStringLiteral("ABOUT"),
                              include_pomodoro_plugin,
                              include_feynman_plugin,
                              include_agenda_plugin,
                              include_gantt_plugin);
    if (documentos.isEmpty()) {
        documentos.append({general_tab_title(), community_fallback_text(CommunityDocKind::ThirdPartyNotices, true)});
    }
    return documentos;
}

QVector<DocumentoSobre> OpcoesSobre::About_Documents_en_US(bool include_pomodoro_plugin,
                                                           bool include_feynman_plugin,
                                                           bool include_agenda_plugin,
                                                           bool include_modelo_plugin,
                                                           bool include_gantt_plugin)
{
    Q_UNUSED(include_modelo_plugin);
    QVector<DocumentoSobre> documentos;
    append_about_document_set(documentos,
                              QString(),
                              general_tab_title(),
                              parent_app_tab_title(),
                              pomodoro_tab_title(),
                              feynman_tab_title(),
                              agenda_tab_title(),
                              gantt_tab_title(),
                              QStringLiteral("ABOUT_en_US.txt"),
                              QStringLiteral("ABOUT_EisenPo_en_US.txt"),
                              QStringLiteral("ABOUT_plugin_pomodoro_en_US.txt"),
                              QStringLiteral("ABOUT_plugin_feynman_en_US.txt"),
                              QStringLiteral("ABOUT_plugin_agenda_en_US.txt"),
                              QStringLiteral("ABOUT_plugin_gantt_en_US.txt"),
                              QStringLiteral("ABOUT"),
                              include_pomodoro_plugin,
                              include_feynman_plugin,
                              include_agenda_plugin,
                              include_gantt_plugin);
    if (documentos.isEmpty()) {
        documentos.append({general_tab_title(), community_fallback_text(CommunityDocKind::ThirdPartyNotices, false)});
    }
    return documentos;
}

QVector<DocumentoSobre> OpcoesSobre::License_Documents_pt_BR(bool include_pomodoro_plugin,
                                                             bool include_feynman_plugin,
                                                             bool include_agenda_plugin,
                                                             bool include_modelo_plugin,
                                                             bool include_gantt_plugin)
{
    Q_UNUSED(include_modelo_plugin);
    return {{general_tab_title(),
             LICENSE_TEXT_PT_BR(include_pomodoro_plugin,
                                include_feynman_plugin,
                                include_agenda_plugin,
                                include_gantt_plugin)}};
}

QVector<DocumentoSobre> OpcoesSobre::License_Documents_en_US(bool include_pomodoro_plugin,
                                                             bool include_feynman_plugin,
                                                             bool include_agenda_plugin,
                                                             bool include_modelo_plugin,
                                                             bool include_gantt_plugin)
{
    Q_UNUSED(include_modelo_plugin);
    return {{general_tab_title(),
             LICENSE_TEXT_EN_US(include_pomodoro_plugin,
                                include_feynman_plugin,
                                include_agenda_plugin,
                                include_gantt_plugin)}};
}

QVector<DocumentoSobre> OpcoesSobre::Contract_Documents_pt_BR(bool include_pomodoro_plugin,
                                                              bool include_feynman_plugin,
                                                              bool include_agenda_plugin,
                                                              bool include_gantt_plugin)
{
    return {{general_tab_title(),
             load_official_or_community(QStringLiteral("CLC_pt_BR.txt"),
                                        QStringLiteral("CLC"),
                                        CommunityDocKind::ContractClc,
                                        true,
                                        include_pomodoro_plugin,
                                        include_feynman_plugin,
                                        include_agenda_plugin,
                                        include_gantt_plugin)}};
}

QVector<DocumentoSobre> OpcoesSobre::Contract_Documents_en_US(bool include_pomodoro_plugin,
                                                              bool include_feynman_plugin,
                                                              bool include_agenda_plugin,
                                                              bool include_gantt_plugin)
{
    return {{general_tab_title(),
             load_official_or_community(QStringLiteral("CLC_en_US.txt"),
                                        QStringLiteral("CLC"),
                                        CommunityDocKind::ContractClc,
                                        false,
                                        include_pomodoro_plugin,
                                        include_feynman_plugin,
                                        include_agenda_plugin,
                                        include_gantt_plugin)}};
}

QVector<DocumentoSobre> OpcoesSobre::Copyright_Documents_pt_BR(bool include_pomodoro_plugin,
                                                               bool include_feynman_plugin,
                                                               bool include_agenda_plugin,
                                                               bool include_gantt_plugin)
{
    return {{general_tab_title(),
             load_official_or_community(QStringLiteral("AVISO_DE_COPYRIGHT_E_SINAL_DISTINTIVO_pt_BR.txt"),
                                        QStringLiteral("COPYRIGHT"),
                                        CommunityDocKind::CopyrightNotice,
                                        true,
                                        include_pomodoro_plugin,
                                        include_feynman_plugin,
                                        include_agenda_plugin,
                                        include_gantt_plugin)}};
}

QVector<DocumentoSobre> OpcoesSobre::Copyright_Documents_en_US(bool include_pomodoro_plugin,
                                                               bool include_feynman_plugin,
                                                               bool include_agenda_plugin,
                                                               bool include_gantt_plugin)
{
    return {{general_tab_title(),
             load_official_or_community(QStringLiteral("COPYRIGHT_AND_DISTINCTIVE_SIGN_NOTICE_en_US.txt"),
                                        QStringLiteral("COPYRIGHT"),
                                        CommunityDocKind::CopyrightNotice,
                                        false,
                                        include_pomodoro_plugin,
                                        include_feynman_plugin,
                                        include_agenda_plugin,
                                        include_gantt_plugin)}};
}

QVector<DocumentoSobre> OpcoesSobre::Notice_Documents_pt_BR(bool include_pomodoro_plugin,
                                                            bool include_feynman_plugin,
                                                            bool include_agenda_plugin,
                                                            bool include_gantt_plugin)
{
    return {{general_tab_title(),
             NOTICE_TEXT_PT_BR(include_pomodoro_plugin,
                               include_feynman_plugin,
                               include_agenda_plugin,
                               include_gantt_plugin)}};
}

QVector<DocumentoSobre> OpcoesSobre::Notice_Documents_en_US(bool include_pomodoro_plugin,
                                                            bool include_feynman_plugin,
                                                            bool include_agenda_plugin,
                                                            bool include_gantt_plugin)
{
    return {{general_tab_title(),
             NOTICE_TEXT_EN_US(include_pomodoro_plugin,
                               include_feynman_plugin,
                               include_agenda_plugin,
                               include_gantt_plugin)}};
}

QString OpcoesSobre::Privacy_Policy_pt_BR(bool include_pomodoro_plugin,
                                          bool include_feynman_plugin,
                                          bool include_agenda_plugin,
                                          bool include_gantt_plugin)
{
    return load_official_or_community(QStringLiteral("Privacy_Policy_pt_BR.txt"),
                                      QStringLiteral("PRIVACY_POLICY"),
                                      CommunityDocKind::PrivacyPolicy,
                                      true,
                                      include_pomodoro_plugin,
                                      include_feynman_plugin,
                                      include_agenda_plugin,
                                      include_gantt_plugin);
}

QString OpcoesSobre::Privacy_Policy_en_US(bool include_pomodoro_plugin,
                                          bool include_feynman_plugin,
                                          bool include_agenda_plugin,
                                          bool include_gantt_plugin)
{
    return load_official_or_community(QStringLiteral("Privacy_Policy_en_US.txt"),
                                      QStringLiteral("PRIVACY_POLICY"),
                                      CommunityDocKind::PrivacyPolicy,
                                      false,
                                      include_pomodoro_plugin,
                                      include_feynman_plugin,
                                      include_agenda_plugin,
                                      include_gantt_plugin);
}

QVector<DocumentoSobre> OpcoesSobre::Privacy_Policy_Documents_pt_BR(bool include_pomodoro_plugin,
                                                                    bool include_feynman_plugin,
                                                                    bool include_agenda_plugin,
                                                                    bool include_gantt_plugin)
{
    return {{general_tab_title(),
             Privacy_Policy_pt_BR(include_pomodoro_plugin,
                                  include_feynman_plugin,
                                  include_agenda_plugin,
                                  include_gantt_plugin)}};
}

QVector<DocumentoSobre> OpcoesSobre::Privacy_Policy_Documents_en_US(bool include_pomodoro_plugin,
                                                                    bool include_feynman_plugin,
                                                                    bool include_agenda_plugin,
                                                                    bool include_gantt_plugin)
{
    return {{general_tab_title(),
             Privacy_Policy_en_US(include_pomodoro_plugin,
                                  include_feynman_plugin,
                                  include_agenda_plugin,
                                  include_gantt_plugin)}};
}

QString OpcoesSobre::History_APP_pt_BR(bool include_pomodoro_plugin,
                                       bool include_feynman_plugin,
                                       bool include_agenda_plugin,
                                       bool include_gantt_plugin)
{
    if (is_community_build()) {
        return community_fallback_text(CommunityDocKind::ThirdPartyNotices, true);
    }
    const QString text = load_text(QStringLiteral("History_APP_pt_BR.txt"),
                                   QStringLiteral("ABOUT"),
                                   include_pomodoro_plugin,
                                   include_feynman_plugin,
                                   include_agenda_plugin,
                                   include_gantt_plugin);
    return !text.trimmed().isEmpty() ? text : community_fallback_text(CommunityDocKind::ThirdPartyNotices, true);
}

QString OpcoesSobre::History_APP_en_US(bool include_pomodoro_plugin,
                                       bool include_feynman_plugin,
                                       bool include_agenda_plugin,
                                       bool include_gantt_plugin)
{
    if (is_community_build()) {
        return community_fallback_text(CommunityDocKind::ThirdPartyNotices, false);
    }
    const QString text = load_text(QStringLiteral("History_APP_en_US.txt"),
                                   QStringLiteral("ABOUT"),
                                   include_pomodoro_plugin,
                                   include_feynman_plugin,
                                   include_agenda_plugin,
                                   include_gantt_plugin);
    return !text.trimmed().isEmpty() ? text : community_fallback_text(CommunityDocKind::ThirdPartyNotices, false);
}

QString OpcoesSobre::RELEASE_NOTES_pt_BR(bool include_pomodoro_plugin,
                                         bool include_feynman_plugin,
                                         bool include_agenda_plugin,
                                         bool include_gantt_plugin)
{
    if (is_community_build()) {
        return community_fallback_text(CommunityDocKind::ThirdPartyNotices, true);
    }
    const QString text = load_text(QStringLiteral("RELEASE NOTES_pt_BR.txt"),
                                   QStringLiteral("RELEASE"),
                                   include_pomodoro_plugin,
                                   include_feynman_plugin,
                                   include_agenda_plugin,
                                   include_gantt_plugin);
    return !text.trimmed().isEmpty() ? text : community_fallback_text(CommunityDocKind::ThirdPartyNotices, true);
}

QString OpcoesSobre::RELEASE_NOTES_en_US(bool include_pomodoro_plugin,
                                         bool include_feynman_plugin,
                                         bool include_agenda_plugin,
                                         bool include_gantt_plugin)
{
    if (is_community_build()) {
        return community_fallback_text(CommunityDocKind::ThirdPartyNotices, false);
    }
    const QString text = load_text(QStringLiteral("RELEASE NOTES_en_US.txt"),
                                   QStringLiteral("RELEASE"),
                                   include_pomodoro_plugin,
                                   include_feynman_plugin,
                                   include_agenda_plugin,
                                   include_gantt_plugin);
    return !text.trimmed().isEmpty() ? text : community_fallback_text(CommunityDocKind::ThirdPartyNotices, false);
}

}  // namespace source::GerenciamentoUI
