# Guia de Contribuição / Contributing Guide — EisenPo

<p align="center">
  <b>Selecione o idioma / Select language:</b><br>
  <a href="#ptbr">🇧🇷 Português (BR)</a> | <a href="#enus">🇺🇸 English (US)</a>
</p>

---

## <a id="ptbr"></a>🇧🇷 Português (BR)

<details>
<summary>Clique para expandir / recolher as instruções em português</summary>

# Contribuindo com o EisenPo

**Versão:** `2026.12.1.0`;  
**Data:** `1 de dezembro de 2026`.

Agradecemos profundamente seu interesse em contribuir com o **EisenPo**! Sua colaboração auxilia no avanço de uma suíte desktop offline e acessível em **C++ / Qt 6.12.0** dedicada à organização estratégica de tarefas (Matriz de Eisenhower), sessões de foco (Pomodoro), aprendizado ativo (Feynman), Registro de Atividades (Agenda/SQLite) e Cronograma Gantt & BIM 4D (código-fonte público licenciado sob GNU AGPLv3 e distribuição comercial oficial paga na Microsoft Store).

> [!NOTE]
> **Sobre o Desenvolvimento, Suporte e Contribuições Externas:**  
> Este projeto é concebido, desenvolvido e mantido primariamente como uma iniciativa pessoal e educacional pelo autor, estudante de Engenharia Civil, em aprendizado contínuo de engenharia de software C++/Qt e algoritmos de gerenciamento de cronogramas.  
> O envio de sugestões, abertura de *Issues* e submissão de *Pull Requests (PRs)* são sempre bem-vindos! Contudo, observe que a revisão de código, o acompanhamento de discussões e o merge ocorrem no ritmo do autor, em regime estritamente voluntário e sem compromisso de prazo ou SLA. Caso um chamado ou PR demore a receber resposta ou não seja incorporado ao branch principal, compreenda essas limitações de disponibilidade. Sob a licença **GNU AGPLv3 (SPDX: `AGPL-3.0-only`)**, você tem plena liberdade para manter um *Fork* independente deste repositório e evoluir suas próprias versões de código (compilando em modo comunitário neutro `-DEISENPO_COMMUNITY_BUILD=ON`, pois a documentação técnica, manuais técnicos e ativos institucionais oficiais permanecem prospectivamente reservados conforme [`AVISO_DE_COPYRIGHT_E_SINAL_DISTINTIVO_pt_BR.txt`](source/assets/eisenhower/COPYRIGHT/AVISO_DE_COPYRIGHT_E_SINAL_DISTINTIVO_pt_BR.txt)).  
> Por se tratar de uma aplicação auxiliar em evolução contínua — podendo conter limitações, falhas humanas ou defeitos de lógica, cálculo de cronogramas (CPM/BIM 4D) ou persistência, não substituindo profissional habilitado (CREA/ART ou CAU/RRT) —, contribuições voltadas a testes unitários automatizados, auditoria de segurança e verificação de algoritmos (`CpmEngine`, `WorkCalendar` e `UnifiedTaskStore`) são especialmente valiosas ([`README.md`](README.md#ptbr) e [EULA Oficial](source/assets/eisenhower/EULA/EULA_pt_BR.txt)).

---

## 1. Código de Conduta

Ao participar deste projeto, você concorda em cumprir nosso [Código de Conduta](CODE_OF_CONDUCT.md#ptbr). Trate todos os colaboradores com respeito, empatia e profissionalismo.

---

## 2. Formas de Contribuir

Você pode colaborar com o **EisenPo** de diversas maneiras:
- **Relatar Bugs:** Identifique falhas na sincronização entre Matriz de Eisenhower, Pomodoro, Feynman, Agenda e Gantt, inconsistências de cálculo no Caminho Crítico (CPM) / calendário de trabalho, problemas de layout ou falhas em exportação/importação (`JSON`, `CSV`, `XLSX`, `PDF`, `ICS`).
- **Acessibilidade e Ergonomia:** Proponha melhorias ergonômicas que reduzam o atrito cognitivo (TDAH/dislexia), atalhos de teclado e legibilidade nos temas Claro e Escuro do Windows 10/11.
- **Qualidade de Código & Testes Automatizados:** Implemente testes unitários CTest (ex.: `CpmEngine`, `WorkCalendar`, `UnifiedTaskStore`) preservando conformidade estrita com **C++23**, isolamento offline e bilinguismo dinâmico.
- **Documentação:** Aprimore os guias (`MANUAL.md`, `docs/user-guide.md`), a documentação arquitetural (`docs/architecture.md`) e os guias de compilação.
- **Internacionalização (i18n):** Revise ou expanda os catálogos `.ts` em `source/language/translations/` e valide a compilação para `.qm` via `lrelease.exe` (Qt LinguistTools) ou utilitário autônomo `Version_Compiler_Editor_cpp`.

---

## 3. Configuração do Ambiente de Desenvolvimento

### 3.1. Pré-requisitos
- **Sistema Operacional:** Windows 10 (build `17763+`) ou Windows 11 x64;
- **Compilador:** **MSVC x64** (Visual Studio 18 / Build Tools `14.52.37025`, Windows SDK `10.0.28000.0`) ou **MinGW-w64 x64** (`C:\Qt\Tools\mingw1510_64`, GCC `15.1.0`);
- **Qt 6.12.0:** Kits `msvc2022_64` e/ou `mingw_64` com os módulos `Core`, `Gui`, `Widgets`, `Multimedia`, `Sql` e `LinguistTools` (`Network` opcional somente com `-DEISENPO_ENABLE_GANTT_HTTP_API=ON`);
- **Ferramentas de Build:** **CMake 3.28+**, **MSBuild / Visual Studio 18 2026** (MSVC puro) e **Ninja 1.13.2** (MinGW-w64);
- **Instaladores (opcional):** **Inno Setup 7** (`ISCC.exe`) para `library/EisenPo.iss`, `library/EisenPo_MSVC.iss` e `library/EisenPo_MinGW.iss`.

> [!NOTE]
> **Compatibilidade C++23 Verificada (`feynman`):** O projeto compila integralmente sob `CMAKE_CXX_STANDARD 23` (`CMAKE_CXX_SCAN_FOR_MODULES OFF`) tanto em **MSVC `14.52.37025`** quanto em **MinGW-w64 `GCC 15.1.0`** com Qt `6.12.0`, após a refatoração do identificador `concept` nos 5 arquivos de `source/modules/feynman/Feynman/` (`concept_text` / `conceito`). Consulte [`docs/technical-audit-and-roadmap.md`](docs/technical-audit-and-roadmap.md#ptbr).

### 3.2. Compilando com Presets Oficiais (`CMakePresets.json`)

Os presets de configuração, build e testes estão separados para o aplicativo principal (`host-*`) e para a suíte automatizada em `tests/` (`suite-*`), nos fluxos **MSVC x64** e **MinGW-w64 x64**:

```powershell
# Clonar o repositório
git clone https://github.com/fernandoncidade/EisenPo_cpp.git
cd EisenPo_cpp

# Configurar e compilar o aplicativo principal (MSVC: build/build_EisenPo_msvc | MinGW: build/build_EisenPo_mingw)
cmake --preset host-qt6-msvc-release
cmake --build --preset host-qt6-msvc-release

cmake --preset host-qt6-mingw-release
cmake --build --preset host-qt6-mingw-release

# Configurar, compilar e executar a suíte de testes Qt Test / CTest (tests/)
cmake --preset suite-msvc-release; cmake --build --preset suite-msvc-release; ctest --preset suite-msvc-release
cmake --preset suite-mingw-release; cmake --build --preset suite-mingw-release; ctest --preset suite-mingw-release
```

*(Veja também [`OBSERVACAO.md`](OBSERVACAO.md#ptbr) e [`CMakePresets.json`](CMakePresets.json) para presets PGO, compilação externa de traduções `.ts -> .qm`, versionamento via `Version_Compiler_Editor_cpp` e empacotamento Inno Setup sem embutir `vc_redist.x64.exe`.)*

---

## 4. Estrutura do Código-Fonte e Diretrizes Arquiteturais

1. **Separação Modular Nativa Integrada (`source/`):**
   - `main.cpp` e `source/app/`: Ponto de entrada Qt 6, aplicativo principal (`EisenhowerMatrixApp`), abas modulares e adaptadores de host;
   - `source/models/`: Modelos Qt de lista e dados compartilhados (`TaskRecordListModel`);
   - `source/modules/`: Todos os quatro módulos de produtividade compilados nativamente no executável `EisenPo.exe` — `pomodoro/`, `feynman/`, `agenda/` e `gantt/` (o módulo Gantt segue Clean Architecture em 4 camadas entre `domain/`, `application/`, `infrastructure/` e `ui/`);
   - `source/services/`: Lógica central de organização, suíte de produtividade (`RecursosProdutividade/`), ações de arquivo (`Arquivo/`), menu de contexto (`MostrarMenuContexto/`), editor de tarefas e manuais embutidos;
   - `source/ui/`: Diálogos, calendários (`CalendarDialog/`, `YearCalendarWidget`), painel lateral PoCa e janela `Sobre` (`OpcoesSobre`);
   - `source/utils/`: Persistência atômica unificada (`UnifiedTaskStore`), caminhos persistentes (`CaminhoPersistenteUtils`), logs (`LogManager`), fontes, ícones e registro interno de módulos;
   - `source/language/`: Gerenciamento de idioma em tempo real e catálogo unificado `translations/*.ts`;
   - `source/assets/`: Documentação institucional oficial de conformidade do autor e licenças (`eisenhower/` e `LICENSES/`); textos institucionais e identidade visual permanecem prospectivamente reservados ao titular dos direitos autorais (`-DEISENPO_COMMUNITY_BUILD=ON` exclui esses ativos em builds comunitários);
   - `tests/`: Suíte automatizada de testes unitários e de integração em Qt Test / CTest (`build/build_SUITE_msvc` e `build/build_SUITE_mingw`).
2. **Segurança de Memória e RAII:** Prefira ponteiros inteligentes (`std::unique_ptr`, `std::shared_ptr`), alocação em pilha e árvore de propriedade pai-filho do `QObject` em vez de ponteiros brutos proprietários.
3. **Soberania de Dados 100% Local-First:** Todas as contribuições devem preservar execução estritamente offline e local em `%LOCALAPPDATA%\EisenPo`, sem telemetria, sem contas obrigatórias e sem conexões de rede não solicitadas.
4. **Bilinguismo Dinâmico (`pt_BR` e `en_US`):** Novos textos visíveis ao usuário devem estar preparados para tradução dinâmica em tempo de execução (`QEvent::LanguageChange` / catálogos `.ts`).

---

## 5. Processo de Envio de Pull Requests

1. Crie uma branch específica a partir de `main` (`git checkout -b feat/minha-melhoria`).
2. Implemente suas alterações preservando o isolamento offline e o bilinguismo `pt_BR` / `en_US`.
3. Caso modifique catálogos `.ts`, compile os `.qm` com `lrelease.exe` (`Version_Compiler_Editor_cpp`); verifique a consistência de versão, a compilação completa e os testes automatizados (`ctest --preset suite-mingw-release` / `suite-msvc-release`) antes de abrir o PR.
4. Utilize mensagens de commit claras e objetivas (ex.: `fix(gantt): corrigir cálculo de folga total em feriados móveis`).
5. Abra o Pull Request usando o modelo oficial (`.github/PULL_REQUEST_TEMPLATE.md`).

---

## 6. Acordo de Contribuição para Duplo Licenciamento (Inbound Dual-License Grant / CLA)

Para preservar a viabilidade jurídica do modelo de **Duplo Licenciamento** do **EisenPo** (**GNU AGPLv3 / `AGPL-3.0-only`** para o repositório público e **EULA Oficial Pago** para os pacotes binários assinados distribuídos pelo titular na Microsoft Store), ao submeter qualquer *Pull Request*, patch ou contribuição de código/documentação a este repositório, **você declara e concorda expressamente** que:

1. **Titularidade e Autoridade:** Sua contribuição é obra original de sua autoria (ou você detém autorização expressa e suficiente de todos os coautores/empregadores para submetê-la nestes termos).
2. **Concessão de Licença Dupla (Inbound Dual-License Grant):** Você concede a **Fernando Nillsson Cidade** (e seus sucessores e cessionários) uma licença **perpétua, mundial, não exclusiva, gratuita (isenta de royalties) e irrevogável** — abrangendo direitos autorais e quaisquer reivindicações essenciais de patentes sobre sua contribuição — para reproduzir, preparar obras derivadas, exibir, executar publicamente, distribuir e **sublicenciar** sua contribuição tanto sob a **GNU AGPLv3 (`AGPL-3.0-only`)** quanto sob licenças comerciais proprietárias (incluindo o **EULA Oficial** do pacote na Microsoft Store e contratos comerciais B2B).
3. **Preservação de Crédito:** Você mantém os direitos morais de autoria sobre sua contribuição e a atribuição de autoria no histórico Git do repositório. Caso não concorde em conceder direitos de duplo licenciamento, você permanece livre para publicar suas alterações em um fork independente exclusivamente sob a **GNU AGPLv3 (`AGPL-3.0-only`)**.

</details>

---

## <a id="enus"></a>🇺🇸 English (US)

<details>
<summary>Click to expand / collapse instructions in English</summary>

# Contributing to EisenPo

**Version:** `2026.12.1.0`;  
**Date:** `December 1, 2026`.

Thank you very much for your interest in contributing to **EisenPo**! Your collaboration helps advance an offline, accessible **C++ / Qt 6.12.0** desktop suite dedicated to strategic task organization (Eisenhower Matrix), focused work sessions (Pomodoro), active learning (Feynman Method), Activity Registration (Agenda/SQLite), and Gantt & 4D BIM Scheduling (public source code under GNU AGPLv3 and official paid commercial distribution on the Microsoft Store).

> [!NOTE]
> **Development Context, Support & External Contributions:**  
> This project is conceived, developed, and maintained primarily as a personal and educational initiative by the author, a Civil Engineering student continuously learning C++/Qt software engineering and schedule management algorithms.  
> Suggestions, *Issues*, and *Pull Requests (PRs)* are always welcome! However, please note that code reviews, discussions, and merges take place at the author's own pace, on a strictly voluntary basis, with no guaranteed response timeframe or SLA. If an issue or PR takes time to be reviewed or is not merged into the main branch, please understand these availability constraints. Under the **GNU AGPLv3 (SPDX: `AGPL-3.0-only`)** license, you have full freedom to maintain an independent *Fork* of this repository and evolve your own code versions (compiling in neutral community mode `-DEISENPO_COMMUNITY_BUILD=ON`, as technical documentation, technical manuals, and official institutional assets remain prospectively reserved per [`COPYRIGHT_AND_DISTINCTIVE_SIGN_NOTICE_en_US.txt`](source/assets/eisenhower/COPYRIGHT/COPYRIGHT_AND_DISTINCTIVE_SIGN_NOTICE_en_US.txt)).  
> Because this is an auxiliary application under ongoing evolution — and may contain limitations, human flaws, or defects in logic, schedule calculation (CPM/4D BIM), or persistence, never replacing a licensed engineer or architect (ART/CREA or RRT/CAU) — contributions targeting automated unit testing, security audits, and algorithm verification (`CpmEngine`, `WorkCalendar`, `UnifiedTaskStore`) are especially valuable ([`README.md`](README.md#enus) and [Official EULA](source/assets/eisenhower/EULA/EULA_en_US.txt)).

---

## 1. Code of Conduct

By participating in this project, you agree to abide by our [Code of Conduct](CODE_OF_CONDUCT.md#enus). Please treat all contributors with respect, empathy, and professionalism.

---

## 2. Ways to Contribute

You can contribute to **EisenPo** in several ways:
- **Bug Reports:** Identify issues in synchronization between the Eisenhower Matrix, Pomodoro, Feynman, Agenda, and Gantt modules, Critical Path Method (CPM) / working-calendar discrepancies, UI layout glitches, or import/export bugs (`JSON`, `CSV`, `XLSX`, `PDF`, `ICS`).
- **Accessibility & Ergonomics:** Suggest ergonomic improvements reducing cognitive friction (ADHD/dyslexia), keyboard shortcuts, and Windows 10/11 Light/Dark theme readability.
- **Code Quality & Automated Tests:** Add CTest unit tests (e.g., `CpmEngine`, `WorkCalendar`, `UnifiedTaskStore`) while preserving strict **C++23** compliance, offline isolation, and dynamic bilingualism.
- **Documentation:** Improve guides (`MANUAL.md`, `docs/user-guide.md`), architecture notes (`docs/architecture.md`), and build guides.
- **Internationalization (i18n):** Review or expand `.ts` translation catalogs under `source/language/translations/` and verify compilation to `.qm` via `lrelease.exe` (Qt LinguistTools) or the standalone `Version_Compiler_Editor_cpp` tool.

---

## 3. Development Environment Setup

### 3.1. Prerequisites
- **Operating System:** Windows 10 (build `17763+`) or Windows 11 x64;
- **Compiler:** **MSVC x64** (Visual Studio 18 / Build Tools `14.52.37025`, Windows SDK `10.0.28000.0`) or **MinGW-w64 x64** (`C:\Qt\Tools\mingw1510_64`, GCC `15.1.0`);
- **Qt 6.12.0:** `msvc2022_64` and/or `mingw_64` kits with `Core`, `Gui`, `Widgets`, `Multimedia`, `Sql`, and `LinguistTools` (`Network` optional only with `-DEISENPO_ENABLE_GANTT_HTTP_API=ON`);
- **Build Tools:** **CMake 3.28+**, **MSBuild / Visual Studio 18 2026** (pure MSVC), and **Ninja 1.13.2** (MinGW-w64);
- **Installers (optional):** **Inno Setup 7** (`ISCC.exe`) for `library/EisenPo.iss`, `library/EisenPo_MSVC.iss`, and `library/EisenPo_MinGW.iss`.

> [!NOTE]
> **Verified C++23 Build (`feynman`):** The project builds cleanly end-to-end under `CMAKE_CXX_STANDARD 23` (`CMAKE_CXX_SCAN_FOR_MODULES OFF`) on both **MSVC `14.52.37025`** and **MinGW-w64 `GCC 15.1.0`** with Qt `6.12.0`, following refactoring of the legacy `concept` identifier in 5 files under `source/modules/feynman/Feynman/` (`concept_text` / `conceito`). See [`docs/technical-audit-and-roadmap.md`](docs/technical-audit-and-roadmap.md#enus).

### 3.2. Building with Official Presets (`CMakePresets.json`)

Configure, build, and test presets are cleanly separated for the main application (`host-*`) and the automated test suite in `tests/` (`suite-*`), across both **MSVC x64** and **MinGW-w64 x64**:

```powershell
# Clone repository
git clone https://github.com/fernandoncidade/EisenPo_cpp.git
cd EisenPo_cpp

# Configure and build the main application (MSVC: build/build_EisenPo_msvc | MinGW: build/build_EisenPo_mingw)
cmake --preset host-qt6-msvc-release
cmake --build --preset host-qt6-msvc-release

cmake --preset host-qt6-mingw-release
cmake --build --preset host-qt6-mingw-release

# Configure, build, and run the automated Qt Test / CTest suite (tests/)
cmake --preset suite-msvc-release; cmake --build --preset suite-msvc-release; ctest --preset suite-msvc-release
cmake --preset suite-mingw-release; cmake --build --preset suite-mingw-release; ctest --preset suite-mingw-release
```

*(See also [`OBSERVACAO.md`](OBSERVACAO.md#enus) and [`CMakePresets.json`](CMakePresets.json) for PGO presets, external `.ts -> .qm` translation compilation, versioning via `Version_Compiler_Editor_cpp`, and Inno Setup packaging without bundling `vc_redist.x64.exe`.)*

---

## 4. Source Layout & Architectural Guidelines

1. **Integrated Native Modular Layout (`source/`):**
   - `main.cpp` & `source/app/`: Qt 6 entry point, main application (`EisenhowerMatrixApp`), module tabs, and host adapters;
   - `source/models/`: Shared Qt list/data models (`TaskRecordListModel`);
   - `source/modules/`: All four productivity modules compiled natively into `EisenPo.exe` — `pomodoro/`, `feynman/`, `agenda/`, and `gantt/` (the Gantt module follows 4-layer Clean Architecture across `domain/`, `application/`, `infrastructure/`, and `ui/`);
   - `source/services/`: Core organizer logic, productivity suite (`RecursosProdutividade/`), file actions (`Arquivo/`), context menu (`MostrarMenuContexto/`), task editor, and built-in manual texts;
   - `source/ui/`: Dialogs, calendars (`CalendarDialog/`, `YearCalendarWidget`), PoCa sidebar, and the `About` window (`OpcoesSobre`);
   - `source/utils/`: Unified atomic store (`UnifiedTaskStore`), persistent paths (`CaminhoPersistenteUtils`), logging (`LogManager`), fonts, icons, and internal module registry;
   - `source/language/`: Runtime language switching and unified translation catalog `translations/*.ts`;
   - `source/assets/`: Official author institutional compliance docs and licenses (`eisenhower/` and `LICENSES/`); official institutional texts and visual identity remain prospectively reserved to the copyright holder (`-DEISENPO_COMMUNITY_BUILD=ON` excludes these assets in community builds);
   - `tests/`: Automated Qt Test / CTest integration and unit test suite (`build/build_SUITE_msvc` and `build/build_SUITE_mingw`).
2. **Memory Safety & RAII:** Prefer smart pointers (`std::unique_ptr`, `std::shared_ptr`), stack allocation, and Qt `QObject` parent-child ownership rather than raw owning pointers.
3. **100% Local-First Data Sovereignty:** All contributions must preserve strictly offline local execution inside `%LOCALAPPDATA%\EisenPo`, with zero telemetry, zero mandatory user accounts, and zero unsolicited network connections.
4. **Dynamic Bilingualism (`pt_BR` and `en_US`):** User-facing strings must be prepared for live runtime switching (`QEvent::LanguageChange` / `.ts` catalogs).

---

## 5. Pull Request Submission Process

1. Create a specific branch from `main` (`git checkout -b feat/my-improvement`).
2. Implement your changes while preserving offline isolation and `pt_BR` / `en_US` bilingual support.
3. If modifying `.ts` catalogs, compile `.qm` files with `lrelease.exe` (`Version_Compiler_Editor_cpp`); verify version consistency, full build, and automated tests (`ctest --preset suite-mingw-release` / `suite-msvc-release`) before opening a PR.
4. Use clear, concise commit messages (e.g., `fix(gantt): fix total float calculation across movable holidays`).
5. Submit the Pull Request using the official template (`.github/PULL_REQUEST_TEMPLATE.md`).

---

## 6. Inbound Dual-License Contribution Grant (CLA)

To preserve the legal viability of **EisenPo**'s **Dual-Licensing** framework (**GNU AGPLv3 / `AGPL-3.0-only`** for the public repository and the author's **Official Paid EULA** for signed binary packages distributed by the rights holder on the Microsoft Store), by submitting any *Pull Request*, patch, or code/documentation contribution to this repository, **you expressly represent and agree** that:

1. **Originality & Authority:** Your contribution is your original work (or you possess express and sufficient authorization from all co-authors/employers to submit it under these terms).
2. **Inbound Dual-License Grant:** You grant **Fernando Nillsson Cidade** (and his successors and assigns) a **perpetual, worldwide, non-exclusive, royalty-free, and irrevocable license** — under copyright and any essential patent claims covering your contribution — to reproduce, prepare derivative works of, publicly display, publicly perform, distribute, and **sublicense** your contribution under both **GNU AGPLv3 (`AGPL-3.0-only`)** and proprietary commercial licenses (including the **Official EULA** for the Microsoft Store package and B2B commercial agreements).
3. **Attribution Preserved:** You retain your moral rights of authorship over your contribution and receive attribution in the repository's Git history. If you do not agree with this dual grant, you remain free to publish your changes in an independent fork solely under **GNU AGPLv3 (`AGPL-3.0-only`)**.

</details>