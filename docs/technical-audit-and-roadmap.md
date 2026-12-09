# Auditoria Técnica, Decisões Arquiteturais e Roadmap / Technical Audit, ADRs & Roadmap — EisenPo

<p align="center">
  <b>Selecione o idioma / Select language:</b><br>
  <a href="#ptbr">🇧🇷 Português (BR)</a> | <a href="#enus">🇺🇸 English (US)</a>
</p>

---

## <a id="ptbr"></a>🇧🇷 Português (BR)

<details open>
<summary>Clique para expandir / recolher a auditoria técnica em português</summary>

**Versão:** `2026.12.1.0`;  
**Data:** `1 de dezembro de 2026`;  
**Autor:** Fernando Nillsson Cidade.  

Este documento consolida a auditoria técnica factual do **EisenPo**, suas Decisões Arquiteturais (ADRs), verificação de build e empacotamento, limitações conhecidas e roadmap técnico evolutivo.

---

## A. Inventário Funcional Verificado no Código-Fonte

| Módulo / Subsistema | Localização (`source/`, `tests/`) | Estado Atual Verificado | Observações Técnicas |
|---|---|---|---|
| **Host Matriz de Eisenhower & Calendário** | `source/app/`, `source/services/`, `source/ui/`, `source/models/` | Implementado e Integrado | 4 quadrantes, 4 layouts + PoCa ($2 \times K$), editor responsivo `EditTaskDialog`, import/export `JSON`/`CSV`/`XLSX`/`PDF`/`ICS`, manual embutido `F1` |
| **Persistência Unificada & Diagnóstico** | `source/utils/{UnifiedTaskStore,LogManager,CaminhoPersistenteUtils}.cpp` | Implementado e Integrado | Gravação atômica `QSaveFile` em `%LOCALAPPDATA%\EisenPo\tarefas.json`, migração legada de `%LOCALAPPDATA%\EisenhowerOrganizer`, logs em `logs/file_eisenpo_*.log` |
| **Módulo Pomodoro** | `source/modules/pomodoro/` | Integrado Nativamente em `EisenPo.exe` | Temporizador com metas individuais (`1`–`999`), diálogo preventivo de metas, alarmes `.wav` (`Qt6::Multimedia`) com carregamento sob demanda |
| **Módulo Feynman** | `source/modules/feynman/` | Integrado Nativamente em `EisenPo.exe` | 5 etapas configuráveis (`feynman_rotulos_config.json`), vínculos locais e **compatibilidade C++23 validada** (`concept_text` / `conceito`) |
| **Módulo Agenda (Registro de Atividades)** | `source/modules/agenda/` | Integrado Nativamente em `EisenPo.exe` | Persistência SQLite (`listas.db`), agendas aninhadas (`agendas/*.json`), modos de cor e apresentação no diálogo `Sobre` |
| **Módulo Gantt & BIM 4D** | `source/modules/gantt/` | Integrado Nativamente em `EisenPo.exe` | Clean Architecture 4 camadas, `CpmEngine` DAG, `WorkCalendar`, feriados de 18 países (Meeus/Jones/Butcher), SQLite `eisenpo_gantt.db`, 5 layouts, tooltips dinâmicos; `api/` isolada atrás de `-DEISENPO_ENABLE_GANTT_HTTP_API=OFF` |
| **Catálogo & Traduções I18N** | `source/language/` | Implementado e Integrado | Bilinguismo dinâmico completo `pt_BR` / `en_US` com resposta a `QEvent::LanguageChange` (`.ts` -> `.qm` via `lrelease` / `Version_Compiler_Editor_cpp`) |
| **Suíte Automatizada (CTest)** | `tests/` | Implementado e Integrado | 9 executáveis Qt Test cobrindo núcleo, store, UI/clickwrap, 4 módulos nativos, API HTTP/RBAC e integridade de ativos/licenças (`suite-{mingw,msvc}-release`) |

---

## B. Fluxo Arquitetural End-to-End

```text
[Interface Host Qt 6.12.0 (EisenhowerMatrixApp / Layouts / PoCa)]
        │
        ├──> [UnifiedTaskStore] ──> Escrita atômica (QSaveFile) -> tarefas.json
        │            │
        │            ├──> [Pomodoro] (ciclos_totais, progresso discreto, Qt6::Multimedia)
        │            ├──> [Feynman]  (etapas, rótulos, arquivos de apoio locais)
        │            ├──> [Agenda]   (listas.db SQLite + agendas/*.json)
        │            └──> [Gantt & BIM 4D] (GanttTaskIntegrationBridge O(1))
        │                       ├──> CpmEngine (DAG, ES/EF/LS/LF, TF/FF)
        │                       ├──> WorkCalendar + Feriados 18 Países (Meeus)
        │                       └──> eisenpo_gantt.db (SQLite) + Bim4DSimulationPanel
        │
        └──> [Suíte Qt Test / CTest (`tests/`)] -> 9 binários (MinGW: build_SUITE_mingw | MSVC: build_SUITE_msvc)
        └──> [Versionamento & Traduções Externas] -> Version_Compiler_Editor_cpp & lrelease (.ts -> .qm)
```

---

## C. Auditoria de Build C++23, Toolchain e Empacotamento Externo

| Frente Auditada | Estado Verificado | Achado / Evidência Real | Ação Recomendada |
|---|---|---|---|
| **CMake / Presets Dual Toolchain (`MSVC` + `MinGW`)** | **Concluído e Verificado (Qt 6.12.0)** | Os presets ativos (`host-qt6-{msvc,mingw}-release` e `suite-{msvc,mingw}-release`) configuraram e compilaram limpos (`código 0`) com MSVC puro (`Visual Studio 18 2026` / MSBuild `18.12.3`, `MSVC 14.52.37025` `v145`, SDK `10.0.28000.0`) e `MinGW-w64 GCC 15.1.0` + `Ninja 1.13.2` (`CMAKE_CXX_SCAN_FOR_MODULES OFF` + `generated/qt.conf`) | Baseline oficial validado |
| **Compatibilidade C++23 (`CMAKE_CXX_STANDARD 23`)** | **Concluído e Verificado** | Identificador `concept` renomeado para `DescriptionParts::concept_text` e `conceito` nos 5 arquivos de `source/modules/feynman/Feynman/` (preservando intactas as chaves JSON `"concept"`). Zero erros C++23 em todo o projeto e módulos | Compilação limpa validada nas 2 toolchains |
| **Isolamento das Distribuições Externas (`D:\MISCELANEAS\VSCode\EisenPo\`)** | **Concluído e Auditado** | Distribuições separadas por toolchain (`EisenPo_cpp_msvc` vs. `EisenPo_cpp_mingw`), 0 DLLs cruzadas, `Qt6Core.dll == 6.12.0.0`, 0 `*.pdb`, 0 `vc_redist` | Paridade e isolamento 100% confirmados |
| **Tamanho de Instaladores Inno Setup (`MSVC` vs `MinGW`)** | **Concluído e Medido** | `EisenPo_msvc_v2026.11.22.0.exe` (**`49,34 MB`** — `51.739.686 bytes`) e `EisenPo_mingw_v2026.11.22.0.exe` (**`53,70 MB`** — `56.304.557 bytes`); remoção total de `vc_redist.x64.exe` (~18 MB) mantendo MSVC menor que MinGW | Compilados via `ISCC.exe` com êxito |
| **Suíte de Testes Automatizados (`CTest`)** | **Concluído e Verificado** | Diretório `tests/` com 9 executáveis Qt Test (`test_core_utils`, `test_store_models`, `test_ui_host`, `test_first_run_and_compliance`, `test_module_{pomodoro,feynman,agenda,gantt}`, `test_frameworks_integrity`) em `build_SUITE_msvc` e `build_SUITE_mingw` | 9/9 aprovados em MinGW e MSVC (`ctest --output-on-failure`) |

---

## D. Registro de Decisões Arquiteturais (ADRs)

- **ADR-001 — Unificação Nativa dos 4 Módulos em `EisenPo.exe`:** Eliminação de `QPluginLoader` e DLLs separadas em `plugins/` em favor da compilação estática/de objetos direta sob `source/modules/`, zerando falhas de carregamento, latência de abertura e falsos positivos em antivírus.
- **ADR-002 — Persistência Unificada Atômica (`UnifiedTaskStore`):** Uso de `QSaveFile` e armazenamento local único em `%LOCALAPPDATA%\EisenPo\` com migração automática de dados legados (`EisenhowerOrganizer`).
- **ADR-003 — Clean Architecture + SQLite no Gantt & BIM 4D:** Desacoplamento entre `domain/` (`CpmEngine`, `WorkCalendar`), `application/services/` (`GanttTaskIntegrationBridge` `O(1)`), `infrastructure/` (`eisenpo_gantt.db`) e `ui/` (`GanttMainWindow`).
- **ADR-004 — Dual Toolchain Qt 6.12.0 + Runtime App-Local sem `vc_redist.x64.exe`:** Preservação de paridade total entre **MSVC 14.52** e **MinGW 15.1.0**, com isolamento estrito de DLLs e redução de ~18 MB no instalador Inno Setup MSVC (`49,34 MB`).
- **ADR-005 — Duplo Licenciamento Transparente (`AGPL-3.0-only` + EULA Oficial Store):** Código-fonte público sob copyleft forte (`GNU AGPLv3`, SPDX `AGPL-3.0-only`), reserva autoral prospectiva sobre documentação e ativos institucionais oficiais (com modo neutro `-DEISENPO_COMMUNITY_BUILD=ON` para forks) e edição comercial **PAGA** oficial na Microsoft Store (`9MW96RN044TT`) sob EULA próprio (substituindo o SALT nos termos do ADA 4.i), com aceite clickwrap na 1ª execução.

---

## E. Limitações Conhecidas e Escopo Experimental

1. **Compatibilidade C++23 em Feynman (Resolvida nesta revisão):** A colisão histórica do identificador `concept` nos 5 arquivos de `source/modules/feynman/Feynman/` foi eliminada (`concept_text` / `conceito`), desbloqueando a compilação estrita `/std:c++23` e `-std=c++23`.
2. **API HTTP Opcional em `source/modules/gantt/Gantt/api/` (Isolada & Endurecida):** `HttpServer` e `RestApiController` ficam excluídos da compilação padrão (`-DEISENPO_ENABLE_GANTT_HTTP_API=OFF`), com bind restrito a `127.0.0.1`, autenticação Bearer obrigatória e remoção de tokens hardcoded em `SecurityService`.
3. **Cobertura Automatizada CTest (`tests/`):** Os 9 executáveis de teste cobrem núcleo utilitário, `UnifiedTaskStore`, interface principal offscreen, aceite clickwrap (`FirstRunEulaDialog`), Pomodoro, Feynman, Agenda, Gantt/CPM/BIM 4D/HttpServer e integridade de licenças e traduções; os diretórios históricos `mocks/` e `packaging/` foram removidos após a centralização externa no projeto `Version_Compiler_Editor_cpp`.
4. **Remoção de `TrialManager` e Aceite Expresso (`FirstRunEulaDialog`):** O código dormente `TrialManager` foi removido do repositório e substituído pelo diálogo modal de aceite expresso na 1ª execução (`ui_17_FirstRunEulaDialog.cpp` persistindo `eula_acceptance.json` localmente).
5. **Escopo Auxiliar e Isenção ("AS IS"):** O aplicativo destina-se a uso auxiliar de produtividade pessoal, estudos e planejamento, não substituindo revisão independente nem engenheiro ou arquiteto legalmente habilitado (`ART/CREA` ou `RRT/CAU`) em cronogramas contratuais ou BIM 4D ([EULA Oficial](../source/assets/eisenhower/EULA/EULA_pt_BR.txt)).

---

## F. Roadmap Técnico Consolidado

| Prioridade | Frente Técnica | Entregas Planejadas | Critério de Aceitação |
|---|---|---|---|
| **P0 (Concluído & Verificado)** | Migração Qt 6.12.0, Dual Licensing & C++23 | Presets MSVC 14.52 / MinGW 15.1.0, refatoração `concept` em `feynman`, correção `generated/qt.conf`, distribuição limpa (`114,97 MB` MSVC / `129,48 MB` MinGW) e instaladores (`49,34 MB` / `53,70 MB`) sem `vc_redist.x64.exe` | Builds limpos (`código 0`) dos 4 presets ativos de release (host/suíte) + PGO opcionais + `ISCC.exe` + auditoria binária concluídos |
| **P1 (Concluído & Verificado)** | Cobertura Automatizada CTest | Suíte de 9 executáveis Qt Test para núcleo, `UnifiedTaskStore`, `CpmEngine`, `WorkCalendar`, UI, módulos nativos e integridade de licenças | `ctest --output-on-failure` verde em MSVC e MinGW (`build_SUITE_{msvc,mingw}`) |
| **P2 (Concluído & Verificado)** | Isolamento da Superfície `Qt6::Network` | Isolar fontes em `Gantt/api/` atrás da opção CMake `-DEISENPO_ENABLE_GANTT_HTTP_API=OFF` + hardening de `HttpServer`/`SecurityService` | `Qt6::Network` desvinculado do alvo principal na compilação padrão |
| **P3** | Interoperabilidade BIM/Planejamento | Importação/exportação MS Project XML e leitura geométrica real de entidades IFC4 para a Simulação 4D | Round-trip de cronogramas e vínculo direto com GUIDs IFC de modelos reais |
| **P4** | Acessibilidade & Temas TDAH/Dislexia | Perfis visuais de baixo estímulo, atalhos configuráveis e contraste aprimorado em alto DPI | Refinamento contínuo nos temas Claro e Escuro do Windows 11 |

</details>

---

## <a id="enus"></a>🇺🇸 English (US)

<details open>
<summary>Click to expand / collapse technical audit in English</summary>

**Version:** `2026.12.1.0`;  
**Date:** `December 1, 2026`;  
**Author:** Fernando Nillsson Cidade.  

This document summarizes the factual technical audit of **EisenPo**, its Architectural Decision Records (ADRs), build and packaging verification findings, known limitations, and evolution roadmap.

---

## A. Verified Functional Inventory

| Module / Subsystem | Location (`source/`, `tests/`) | Current Verified Status | Technical Notes |
|---|---|---|---|
| **Eisenhower Matrix Host & Calendars** | `source/app/`, `source/services/`, `source/ui/`, `source/models/` | Implemented & Integrated | 4 quadrants, 4 layouts + PoCa ($2 \times K$), responsive `EditTaskDialog`, `JSON`/`CSV`/`XLSX`/`PDF`/`ICS` import/export, built-in `F1` manual |
| **Unified Persistence & Diagnostics** | `source/utils/{UnifiedTaskStore,LogManager,CaminhoPersistenteUtils}.cpp` | Implemented & Integrated | Atomic `QSaveFile` commits to `%LOCALAPPDATA%\EisenPo\tarefas.json`, legacy migration from `%LOCALAPPDATA%\EisenhowerOrganizer`, logs in `logs/file_eisenpo_*.log` |
| **Pomodoro Module** | `source/modules/pomodoro/` | Natively Built into `EisenPo.exe` | Timers with individual cycle targets (`1`–`999`), Cycle Target Warning dialog, lazy-loaded `.wav` audio alarms (`Qt6::Multimedia`) |
| **Feynman Module** | `source/modules/feynman/` | Natively Built into `EisenPo.exe` | 5 customizable steps (`feynman_rotulos_config.json`), linked local files, and **verified C++23 compatibility** (`concept_text` / `conceito`) |
| **Agenda (Activity Registration)** | `source/modules/agenda/` | Natively Built into `EisenPo.exe` | Local SQLite DB (`listas.db`), nested custom schedules (`agendas/*.json`), independent color themes, represented in `About` |
| **Gantt & 4D BIM Module** | `source/modules/gantt/` | Natively Built into `EisenPo.exe` | 4-layer Clean Architecture, DAG `CpmEngine`, `WorkCalendar`, 18-country Holiday Manager (Meeus/Jones/Butcher), SQLite `eisenpo_gantt.db`, 5 layouts, live tooltips; `api/` gated behind `-DEISENPO_ENABLE_GANTT_HTTP_API=OFF` |
| **I18N Catalogs & Translations** | `source/language/` | Implemented & Integrated | Full dynamic bilingualism `pt_BR` / `en_US` reacting to `QEvent::LanguageChange` (`.ts` -> `.qm` via `lrelease` / `Version_Compiler_Editor_cpp`) |
| **Automated Test Suite (CTest)** | `tests/` | Implemented & Integrated | 9 Qt Test executables covering core utils, store, offscreen UI/clickwrap, all 4 native modules, HTTP API/RBAC, and assets/license integrity (`suite-{mingw,msvc}-release`) |

---

## B. End-to-End Architecture Flow

```text
[Host Presentation Qt 6.12.0 (EisenhowerMatrixApp / Layouts / PoCa)]
        │
        ├──> [UnifiedTaskStore] ──> Atomic QSaveFile commits -> tarefas.json
        │            │
        │            ├──> [Pomodoro] (ciclos_totais, discrete progress, Qt6::Multimedia)
        │            ├──> [Feynman]  (steps, custom labels, local linked files)
        │            ├──> [Agenda]   (listas.db SQLite + agendas/*.json)
        │            └──> [Gantt & 4D BIM] (GanttTaskIntegrationBridge O(1))
        │                       ├──> CpmEngine (DAG, ES/EF/LS/LF, TF/FF)
        │                       ├──> WorkCalendar + 18-Country Holidays (Meeus)
        │                       └──> eisenpo_gantt.db (SQLite) + Bim4DSimulationPanel
        │
        └──> [Qt Test / CTest Suite (`tests/`)] -> 9 binaries (MinGW: build_SUITE_mingw | MSVC: build_SUITE_msvc)
        └──> [External Versioning & Translations] -> Version_Compiler_Editor_cpp & lrelease (.ts -> .qm)
```

---

## C. C++23 Build, Toolchain & External Deployment Audit

| Audited Area | Verified State | Real Finding / Evidence | Recommended Action |
|---|---|---|---|
| **Dual Toolchain CMake/Presets (`MSVC` + `MinGW`)** | **Completed & Verified (Qt 6.12.0)** | Active presets (`host-qt6-{msvc,mingw}-release` and `suite-{msvc,mingw}-release`) configured and built cleanly (`exit code 0`) with pure MSVC (`Visual Studio 18 2026` / MSBuild `18.12.3`, `MSVC 14.52.37025` `v145`, SDK `10.0.28000.0`) and `MinGW-w64 GCC 15.1.0` + `Ninja 1.13.2` (`CMAKE_CXX_SCAN_FOR_MODULES OFF` + `generated/qt.conf`) | Official baseline verified |
| **C++23 Compatibility (`CMAKE_CXX_STANDARD 23`)** | **Completed & Verified** | Legacy `concept` identifier renamed to `DescriptionParts::concept_text` and `conceito` across the 5 files in `source/modules/feynman/Feynman/` (keeping `"concept"` JSON keys unchanged); zero C++23 build errors project-wide | Clean builds verified across both toolchains |
| **Clean External Distributions (`D:\MISCELANEAS\VSCode\EisenPo\`)** | **Completed & Audited** | Isolated distributions per toolchain (`EisenPo_cpp_msvc` vs. `EisenPo_cpp_mingw`), zero cross-toolchain DLL leakage, `Qt6Core.dll == 6.12.0.0`, 0 `*.pdb`, 0 `vc_redist` | Full isolation and parity confirmed |
| **Inno Setup Installer Balance (`MSVC` vs `MinGW`)** | **Completed & Measured** | `EisenPo_msvc_v2026.11.22.0.exe` (**`49.34 MB`** — `51,739,686 bytes`) and `EisenPo_mingw_v2026.11.22.0.exe` (**`53.70 MB`** — `56,304,557 bytes`); `vc_redist.x64.exe` (~18 MB) eliminated, making the MSVC installer smaller than MinGW | Compiled via `ISCC.exe` with exit code 0 |
| **Automated Test Suite (`CTest`)** | **Completed & Verified** | `tests/` suite with 9 Qt Test executables (`test_core_utils`, `test_store_models`, `test_ui_host`, `test_first_run_and_compliance`, `test_module_{pomodoro,feynman,agenda,gantt}`, `test_frameworks_integrity`) in `build_SUITE_msvc` and `build_SUITE_mingw` | 9/9 passing on both MinGW and MSVC (`ctest --output-on-failure`) |

---

## D. Architectural Decision Records (ADRs)

- **ADR-001 — Native In-Tree Unification into `EisenPo.exe`:** Replaced `QPluginLoader` and separate plugin DLLs under `plugins/` with direct static/object compilation under `source/modules/`, eliminating load failures, startup lag, and false-positive antivirus blocks.
- **ADR-002 — Unified Atomic Task Persistence (`UnifiedTaskStore`):** Adopted `QSaveFile` atomic writes in `%LOCALAPPDATA%\EisenPo\` with transparent migration from legacy `EisenhowerOrganizer` directories.
- **ADR-003 — Clean Architecture + SQLite for Gantt & 4D BIM:** Enforced strict decoupling across `domain/` (`CpmEngine`, `WorkCalendar`), `application/services/` (`GanttTaskIntegrationBridge` `O(1)`), `infrastructure/` (`eisenpo_gantt.db`), and `ui/` (`GanttMainWindow`).
- **ADR-004 — Qt 6.12.0 Dual Toolchain + App-Local Runtime without `vc_redist.x64.exe`:** Preserved full parity between **MSVC 14.52** and **MinGW 15.1.0**, isolating runtime DLLs and cutting ~18 MB from the MSVC Inno Setup installer (`49.34 MB`).
- **ADR-005 — Transparent Dual Licensing (`AGPL-3.0-only` + Official Store EULA):** Strong-copyleft source availability (`GNU AGPLv3`, SPDX `AGPL-3.0-only`), prospective copyright reservation over technical manuals and official Store institutional assets (with neutral `-DEISENPO_COMMUNITY_BUILD=ON` mode for forks), and official **PAID** commercial distribution on the Microsoft Store (`9MW96RN044TT`) under the author's Official EULA (superseding SALT under ADA 4.i) with first-run clickwrap acceptance.

---

## E. Known Limitations & Experimental Scope

1. **C++23 Compatibility in Feynman (Resolved in This Revision):** The legacy `concept` identifier collision across the 5 files under `source/modules/feynman/Feynman/` has been resolved (`concept_text` / `conceito`), enabling clean `/std:c++23` and `-std=c++23` builds.
2. **Optional HTTP API Sources (`source/modules/gantt/Gantt/api/` — Gated & Hardened):** `HttpServer` and `RestApiController` are excluded from default builds via `-DEISENPO_ENABLE_GANTT_HTTP_API=OFF`, locked to `127.0.0.1` loopback with mandatory Bearer auth and zero hardcoded tokens in `SecurityService`.
3. **Automated CTest Coverage (`tests/`):** All 9 Qt Test executables verify core utils, `UnifiedTaskStore`, offscreen host UI, first-run clickwrap (`FirstRunEulaDialog`), Pomodoro, Feynman, Agenda, Gantt/CPM/4D BIM/HttpServer, and license/translation integrity; legacy `mocks/` and `packaging/` directories were removed after externalizing version/i18n automation to `Version_Compiler_Editor_cpp`.
4. **Removal of `TrialManager` & First-Run Clickwrap (`FirstRunEulaDialog`):** Dead `TrialManager` code has been removed and replaced by explicit first-run terms acceptance (`ui_17_FirstRunEulaDialog.cpp` saving `eula_acceptance.json` locally).
5. **Auxiliary Scope & Disclaimer ("AS IS"):** Built for auxiliary personal productivity, study, and planning use; never replaces independent verification or a legally licensed engineer or architect (`ART/CREA` or `RRT/CAU`) on contractual or 4D BIM schedules ([Official EULA](../source/assets/eisenhower/EULA/EULA_en_US.txt)).

---

## F. Consolidated Technical Roadmap

| Priority | Workstream | Planned Deliverables | Acceptance Criterion |
|---|---|---|---|
| **P0 (Completed & Verified)** | Qt 6.12.0 Migration, Dual Licensing & C++23 | MSVC 14.52 / MinGW 15.1.0 presets, `concept` refactoring in `feynman`, `generated/qt.conf` fix, clean deployments (`114.97 MB` MSVC / `129.48 MB` MinGW) and installers (`49.34 MB` / `53.70 MB`) without `vc_redist.x64.exe` | Clean builds (`exit code 0`) across all 4 active host/suite release presets + optional PGO presets + `ISCC.exe` + binary audit passed |
| **P1 (Completed & Verified)** | Automated CTest Coverage | 9 Qt Test executables covering core utils, `UnifiedTaskStore`, `CpmEngine`, `WorkCalendar`, UI, native modules, and license/asset integrity | Green `ctest --output-on-failure` on both MSVC and MinGW (`build_SUITE_{msvc,mingw}`) |
| **P2 (Completed & Verified)** | `Qt6::Network` Surface Cleanup | Gate `Gantt/api/` sources behind `-DEISENPO_ENABLE_GANTT_HTTP_API=OFF` + harden `HttpServer`/`SecurityService` | `Qt6::Network` unlinked from the main target in default builds |
| **P3** | BIM / Project Interoperability | MS Project XML import/export and real geometric IFC4 entity parsing for 4D Simulation | Real-world IFC GUID timeline round-trip |
| **P4** | ADHD/Dyslexia Accessibility Profiles | Low-stimulation focus themes, customizable shortcuts, and improved high-DPI contrast | Continuous refinement across Windows 11 Light/Dark themes |

</details>
