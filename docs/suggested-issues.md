# Sugestões de Issues e Roadmap / Suggested Issues & Roadmap — EisenPo

<p align="center">
  <b>Selecione o idioma / Select language:</b><br>
  <a href="#ptbr">🇧🇷 Português (BR)</a> | <a href="#enus">🇺🇸 English (US)</a>
</p>

---

## <a id="ptbr"></a>🇧🇷 Português (BR)

<details>
<summary>Clique para expandir / recolher sugestões em português</summary>

# EisenPo — Backlog Técnico e Sugestões para Contribuidores

**Versão:** `2026.12.1.0`;  
**Data:** `1 de dezembro de 2026`.

Este documento reúne tópicos técnicos, modernizações de código e melhorias de produtividade e segurança identificadas para orientar colaboradores interessados no **EisenPo**.

---

### [CONCLUÍDA] Issue 1: Renomear Identificador `concept` no Módulo Feynman para Compatibilidade Plena com C++23
- **Área:** `feynman` / `c++23`;
- **Status:** **Concluída e Verificada** (MSVC `14.52.37025` e MinGW-w64 `15.1.0`);
- **Descrição:** O identificador `concept` nos 5 arquivos de `source/modules/feynman/Feynman/` (`feynman_metodo_helpers.{hpp,cpp}`, `fey_01_FeynmanWorker.cpp`, `fey_03_setup_ui.cpp` e `fey_07_salvar_conceito_atual.cpp`) foi renomeado para `DescriptionParts::concept_text` e `conceito` (preservando intactas todas as chaves JSON/internas `"concept"`), e `CMAKE_CXX_SCAN_FOR_MODULES OFF` foi definido nos `CMakeLists.txt`.
- **Benefício Alcançado:** Todos os presets ativos (`host-qt6-{msvc,mingw}-release` e `suite-{msvc,mingw}-release`) compilam limpos em C++23 estrito (MSVC puro via MSBuild / `Visual Studio 18 2026` e MinGW via Ninja).

---

### [CONCLUÍDA] Issue 2: Criar Suíte de Testes Automatizados (`CTest`) para `EisenPo` e Todos os Módulos
- **Área:** `tests` / `qualidade`;
- **Status:** **Concluída e Verificada** (`suite-msvc-release` -> `build/build_SUITE_msvc` e `suite-mingw-release` -> `build/build_SUITE_mingw`);
- **Descrição:** Suíte modular em `tests/` (Qt Test + CTest com 9 executáveis de teste cobrindo `AppConfig`, `UnifiedTaskStore`, `TaskRecordListModel`, `EisenhowerMatrixApp` offscreen, `FirstRunEulaDialog`, `Pomodoro`, `Feynman`, `Agenda`, `Gantt/CPM/BIM 4D/HttpServer` e integridade de licenças/traduções).
- **Benefício Alcançado:** Regressões algorítmicas, de UI, persistência e conformidade passam a ser detectadas automaticamente antes de novos lançamentos.

---

### [CONCLUÍDA] Issue 3: Isolar Código Opcional de API HTTP (`Gantt/api/`) para Eliminar Dependência `Qt6::Network` por Padrão
- **Área:** `gantt` / `segurança` / `deploy`;
- **Status:** **Concluída e Verificada** (`-DEISENPO_ENABLE_GANTT_HTTP_API=OFF` por padrão);
- **Descrição:** `source/modules/gantt/Gantt/api/HttpServer.{hpp,cpp}` e `RestApiController.{hpp,cpp}` foram isolados atrás da opção CMake `EISENPO_ENABLE_GANTT_HTTP_API=OFF`, tornando `Qt6::Network` condicional; adicionalmente, `HttpServer` restringe bind padrão a `127.0.0.1`, `RestApiController` exige autenticação Bearer obrigatória em todas as rotas e `SecurityService` gera tokens aleatórios via `QRandomGenerator::system()` sem tokens hardcoded.
- **Benefício Alcançado:** Superfície de rede zero na compilação padrão e conformidade com a GNU AGPLv3 Seção 13.

---

### Issue 4: Fixar SHAs de GitHub Actions e Adicionar Verificação Automática de Build no CI
- **Área:** `.github/workflows` / `ci`;
- **Dificuldade:** Média;
- **Descrição:** Fixar ações por SHA de 40 caracteres no workflow `.github/workflows/update-readme-version.yml` e adicionar fluxo de verificação em PRs executando `ctest --preset suite-msvc-release` / `suite-mingw-release`, validação `.ts` -> `.qm` via `lrelease` e build automatizado em Windows (`MSVC` e `MinGW`).
- **Benefício:** Maior segurança na cadeia de suprimentos e garantia contínua de sincronia documental.

---

### Issue 5: Interoperabilidade Estendida no Gantt & BIM 4D (MS Project XML e Leitura IFC4 Direta) + Perfis TDAH/Dislexia
- **Área:** `gantt` / `acessibilidade` / `ui`;
- **Dificuldade:** Avançada;
- **Descrição:** Expandir a exportação/importação CSV atual do módulo Gantt & BIM 4D para suportar troca estruturada via MS Project XML e leitura direta de GUIDs e propriedades temporais de arquivos `.ifc`; paralelamente, oferecer perfis visuais de alto contraste e baixo ruído cognitivo focados em usuários com TDAH e dislexia.
- **Benefício:** Integração direta com fluxos BIM reais de obras/projetos e maior conforto cognitivo no uso diário.

</details>

---

## <a id="enus"></a>🇺🇸 English (US)

<details>
<summary>Click to expand / collapse suggested issues in English</summary>

# EisenPo — Technical Backlog & Contributor Suggestions

**Version:** `2026.12.1.0`;  
**Date:** `December 1, 2026`.

This document compiles key technical enhancements, code modernization tasks, and security/usability improvements mapped for contributors to **EisenPo**.

---

### [COMPLETED] Issue 1: Rename `concept` Identifier in the Feynman Module for Full C++23 Compatibility
- **Area:** `feynman` / `c++23`;
- **Status:** **Completed & Verified** (MSVC `14.52.37025` and MinGW-w64 `15.1.0`);
- **Description:** Renamed the legacy `concept` member/parameter identifier across the 5 files under `source/modules/feynman/Feynman/` (`feynman_metodo_helpers.{hpp,cpp}`, `fey_01_FeynmanWorker.cpp`, `fey_03_setup_ui.cpp`, and `fey_07_salvar_conceito_atual.cpp`) to `DescriptionParts::concept_text` and `conceito` (keeping all JSON/internal `"concept"` literal keys intact), alongside `CMAKE_CXX_SCAN_FOR_MODULES OFF` in both `CMakeLists.txt` files.
- **Outcome:** All active build presets (`host-qt6-{msvc,mingw}-release` and `suite-{msvc,mingw}-release`) compile cleanly under strict C++23 (pure MSVC via MSBuild / `Visual Studio 18 2026` and MinGW via Ninja).

---

### [COMPLETED] Issue 2: Introduce Automated `CTest` Unit Test Suite for `EisenPo` & All Native Modules
- **Area:** `tests` / `quality`;
- **Status:** **Completed & Verified** (`suite-msvc-release` -> `build/build_SUITE_msvc` and `suite-mingw-release` -> `build/build_SUITE_mingw`);
- **Description:** Modular Qt Test / CTest suite under `tests/` (9 test executables covering `AppConfig`, `UnifiedTaskStore`, `TaskRecordListModel`, offscreen `EisenhowerMatrixApp`, `FirstRunEulaDialog`, `Pomodoro`, `Feynman`, `Agenda`, `Gantt/CPM/4D BIM/HttpServer`, and license/translation integrity).
- **Outcome:** Automated regression detection across core persistence, scheduling math, UI flows, and compliance prior to every release.

---

### [COMPLETED] Issue 3: Gate Optional HTTP API Sources (`Gantt/api/`) to Drop `Qt6::Network` by Default
- **Area:** `gantt` / `security` / `deploy`;
- **Status:** **Completed & Verified** (`-DEISENPO_ENABLE_GANTT_HTTP_API=OFF` by default);
- **Description:** `source/modules/gantt/Gantt/api/HttpServer.{hpp,cpp}` and `RestApiController.{hpp,cpp}` are now gated behind `EISENPO_ENABLE_GANTT_HTTP_API=OFF`, making `Qt6::Network` conditional; additionally, `HttpServer` enforces `127.0.0.1` loopback binding by default, `RestApiController` mandates Bearer authentication on every route, and `SecurityService` generates random tokens via `QRandomGenerator::system()` with zero hardcoded tokens.
- **Outcome:** Zero network linkage in default builds and clear alignment with GNU AGPLv3 Section 13.

---

### Issue 4: Pin GitHub Actions by Commit SHA & Add Automated PR Verification CI
- **Area:** `.github/workflows` / `ci`;
- **Difficulty:** Medium;
- **Description:** Pin workflow actions in `.github/workflows/update-readme-version.yml` to immutable 40-char commit SHAs and add PR checks executing `ctest --preset suite-msvc-release` / `suite-mingw-release`, `.ts` -> `.qm` translation checks via `lrelease`, and Windows (`MSVC` / `MinGW`) build verification.
- **Benefit:** Stronger CI supply-chain hygiene and continuous documentation synchronization.

---

### Issue 5: Extended Gantt & 4D BIM Interoperability (MS Project XML & Direct IFC4 Parsing) + ADHD/Dyslexia Visual Profiles
- **Area:** `gantt` / `accessibility` / `ui`;
- **Difficulty:** Advanced;
- **Description:** Extend the current Gantt CSV exchange with MS Project XML support and direct IFC4 GUID and temporal property extraction for 4D simulations, alongside high-contrast, low-cognitive-noise visual profiles tailored for ADHD and dyslexia accessibility.
- **Benefit:** Seamless integration with real-world BIM workflows and improved daily cognitive ergonomics.

</details>
