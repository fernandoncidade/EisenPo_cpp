# Modelo de Pull Request / Pull Request Template

<p align="center">
  <b>Selecione o idioma / Select language:</b><br>
  <a href="#ptbr">🇧🇷 Português (BR)</a> | <a href="#enus">🇺🇸 English (US)</a>
</p>

> [!NOTE]
> **Aviso ao Colaborador / Contributor Notice:**  
> 🇧🇷 *Este repositório é um projeto pessoal mantido pelo autor em ritmo próprio de aprendizado em C++/Qt e engenharia de produtividade. Pull Requests são bem-vindos, mas a análise e incorporação de código ocorrem de forma voluntária e sem compromisso de prazo. Caso não haja manifestação ou merge, sinta-se plenamente livre para manter e utilizar suas melhorias em seu próprio fork sob a licença GNU AGPLv3.*  
> 🇺🇸 *This repository is a personal project maintained by the author at their own pace of learning in C++/Qt and productivity engineering. Pull Requests are welcome, but review and merging take place voluntarily without any guaranteed timeframe. If there is no response or merge, please feel free to maintain and use your improvements in your own fork under the GNU AGPLv3 license.*

---

## <a id="ptbr"></a>🇧🇷 Português (BR)

<details>
<summary>Clique para expandir / recolher o template em português</summary>

## Descrição
Descreva sucintamente o objetivo deste PR, os módulos afetados e qual issue ele soluciona.

## Tipo de Alteração
- [ ] Correção de bug no Host (`EisenPo` / Matriz de Eisenhower / Calendário / `UnifiedTaskStore`)
- [ ] Alteração em módulo nativo (`Pomodoro`, `Feynman`, `Agenda`, `Gantt & BIM 4D`)
- [ ] Melhoria de interface, ergonomia, acessibilidade (TDAH/dislexia) ou temas Claro/Escuro
- [ ] Internacionalização e localização (`source/language/translations/*.ts` -> `.qm`)
- [ ] Build, CMake, presets (`CMakePresets.json`), implantação limpa ou scripts Inno Setup
- [ ] Atualização de documentação (`README.md`, `MANUAL.md`, `docs/`, `source/assets/`)

## Verificação e Compilação
- [ ] Aplicativo principal e suíte de testes automatizados compilados e verificados (`host-qt6-{msvc,mingw}-release` em `build/build_EisenPo_{msvc,mingw}` e `suite-{msvc,mingw}-release` via `ctest --test-dir build/build_SUITE_{mingw,msvc}`)
- [ ] Traduções `.ts` -> `.qm` compiladas via `lrelease` / `Version_Compiler_Editor_cpp` (quando houver mudanças em `.ts`)
- [ ] Consistência de versões/datas sincronizada via `Version_Compiler_Editor_cpp` (quando aplicável)

## Conformidade Arquitetural
- [ ] O software permanece estritamente **100% local e offline**, sem telemetria nem chamadas de rede não solicitadas.
- [ ] A persistência em `%LOCALAPPDATA%\EisenPo` (`tarefas.json`, SQLite `listas.db` / `eisenpo_gantt.db`, configurações) mantém segurança e retrocompatibilidade.
- [ ] Textos visíveis ao usuário respondem dinamicamente à troca de idioma em tempo de execução (`pt_BR` / `en_US`).

## Issues Relacionadas
Fixes #(número da issue)

## Acordo de Contribuição (CLA — Inbound Dual-License Grant)
- [ ] Li o [`CONTRIBUTING.md`](../CONTRIBUTING.md#ptbr) e concordo com a concessão de licença dupla (**Inbound Dual-License Grant**) ao titular do projeto para redistribuição sob **GNU AGPLv3 (`AGPL-3.0-only`)** e sob o **EULA Oficial** da edição comercial paga.

</details>

---

## <a id="enus"></a>🇺🇸 English (US)

<details>
<summary>Click to expand / collapse template in English</summary>

## Description
Briefly describe the purpose of this PR, affected modules, and which issue it addresses.

## Type of Change
- [ ] Bug fix in Host (`EisenPo` / Eisenhower Matrix / Calendar / `UnifiedTaskStore`)
- [ ] Change in native module (`Pomodoro`, `Feynman`, `Agenda`, `Gantt & 4D BIM`)
- [ ] UI, ergonomics, accessibility (ADHD/dyslexia), or Light/Dark theme enhancement
- [ ] Internationalization / Localization (`source/language/translations/*.ts` -> `.qm`)
- [ ] Build system, CMake presets (`CMakePresets.json`), clean deployment, or Inno Setup scripts
- [ ] Documentation updates (`README.md`, `MANUAL.md`, `docs/`, `source/assets/`)

## Build & Verification
- [ ] Main app and automated test suite built and verified (`host-qt6-{msvc,mingw}-release` under `build/build_EisenPo_{msvc,mingw}` and `suite-{msvc,mingw}-release` via `ctest --test-dir build/build_SUITE_{mingw,msvc}`)
- [ ] Translations compiled (`.ts` -> `.qm`) via `lrelease` / `Version_Compiler_Editor_cpp` (if `.ts` files changed)
- [ ] Version/date consistency synchronized via `Version_Compiler_Editor_cpp` (if applicable)

## Architectural Compliance
- [ ] The software remains strictly **100% local-first and offline** with zero telemetry or unsolicited network calls.
- [ ] Persistence in `%LOCALAPPDATA%\EisenPo` (`tarefas.json`, SQLite `listas.db` / `eisenpo_gantt.db`, configs) remains safe and backward-compatible.
- [ ] User-facing strings update dynamically on runtime language switches (`pt_BR` / `en_US`).

## Related Issues
Fixes #(issue number)

## Contributor Agreement (Inbound Dual-License Grant / CLA)
- [ ] I have read [`CONTRIBUTING.md`](../CONTRIBUTING.md#enus) and agree to the **Inbound Dual-License Grant** to the project rights holder permitting redistribution under both **GNU AGPLv3 (`AGPL-3.0-only`)** and the author's **Official Paid EULA**.

</details>