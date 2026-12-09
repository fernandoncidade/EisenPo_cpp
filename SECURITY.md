# Política de Segurança / Security Policy — EisenPo

<p align="center">
  <b>Selecione o idioma / Select language:</b><br>
  <a href="#ptbr">🇧🇷 Português (BR)</a> | <a href="#enus">🇺🇸 English (US)</a>
</p>

---

## <a id="ptbr"></a>🇧🇷 Português (BR)

<details>
<summary>Clique para expandir / recolher a política em português</summary>

# Política de Segurança

**Versão:** `2026.12.1.0`;  
**Data:** `1 de dezembro de 2026`.

## 1. Versões com Suporte Oficial

Atualizações e análises de segurança concentram-se na linha de lançamento atual:

| Versão | Suportada |
|:---:|:---:|
| `v2026.12.x` | :white_check_mark: |
| `< v2026.12` | :x: |

---

## 2. Como Relatar uma Vulnerabilidade

Levamos a integridade dos dados locais, a estabilidade e a segurança do **EisenPo** com seriedade, atenção e transparência.

Se você identificou uma potencial vulnerabilidade de segurança (como erro de análise em arquivos malformados ao importar `.json`, `.csv`, `.xlsx`, `.pdf` ou `.ics`, defeitos de segurança de memória, manipulação insegura de caminhos no vínculo de arquivos ou falhas de isolamento em bancos SQLite locais):

1. **NÃO divulgue vulnerabilidades publicamente em issues ou discussões abertas no GitHub.**
2. Envie o relato de forma privada por meio do recurso **GitHub Security Advisories** na aba [Security](https://github.com/fernandoncidade/EisenPo_cpp/security/advisories/new) do repositório ou contate o mantenedor diretamente por e-mail (`linceu_lighthouse@outlook.com`).
3. Por favor, inclua em seu relato:
   - Descrição detalhada da vulnerabilidade encontrada;
   - Passo a passo reprodutível e, quando aplicável, um arquivo de exemplo sanitizado (`.json`, `.csv`, `.xlsx`, `.pdf`, `.ics`);
   - Impacto estimado nos fluxos locais do aplicativo ou na suíte automatizada de testes (`tests/`);
   - Sugestões técnicas de mitigação ou correção, caso possua.

### Prazos e Processo de Resposta
- O mantenedor envidará os melhores esforços para acusar recebimento e avaliar relatos em tempo hábil, refletindo o caráter estritamente voluntário e pessoal da manutenção do projeto (sem SLA comercial).
- Após avaliação e correção, será publicada uma atualização de lançamento e divulgação coordenada quando pertinente.

---

## 3. Compromissos Arquiteturais de Segurança

- **100% Autônomo, Local e Offline em Tempo de Execução:** Todo o ecossistema do **EisenPo** (Matriz de Eisenhower, Pomodoro, Feynman, Agenda e Gantt & BIM 4D) opera exclusivamente no dispositivo local do usuário, com persistência em `%LOCALAPPDATA%\EisenPo` (`tarefas.json`, `eula_acceptance.json`, `listas.db`, `eisenpo_gantt.db`, configurações locais e logs). O executável em execução possui zero telemetria, zero contas de usuário e zero comunicação com servidores remotos. *(Nota de auditoria transparente: os fontes opcionais da API HTTP em `source/modules/gantt/Gantt/api/` ficam isolados atrás de `-DEISENPO_ENABLE_GANTT_HTTP_API=OFF` — excluídos da compilação padrão — e restritos a loopback `127.0.0.1` com autenticação Bearer obrigatória e sem tokens fixos em código caso venham a ser explicitamente compilados.)*
- **Persistência Local Atômica & Bancos SQLite Embarcados:** O armazenamento unificado de tarefas (`UnifiedTaskStore`), layouts e configurações utiliza gravação atômica segura (`QSaveFile`) para evitar corrupção em falhas ou quedas de energia, e os dados relacionais locais de Agenda (`listas.db`) e Gantt (`eisenpo_gantt.db`) permanecem em bancos SQLite locais.
- **Vínculo de Arquivos Sob Ação Explícita do Usuário:** Ao vincular arquivos externos em tarefas da Matriz de Eisenhower ou estudos do módulo Feynman, apenas os caminhos locais são armazenados e os arquivos externos são abertos unicamente mediante clique ou comando explícito do usuário via manipuladores padrão do sistema operacional.
- **Isolamento Estrito de Runtime por Toolchain (MSVC x64 vs. MinGW-w64 x64):** Os scripts CMake de implantação (`copy_msvc_runtime.cmake`, `copy_mingw_runtime.cmake`, `prune_optional_root_runtime_dlls.cmake`, `qt.conf`) e scripts Inno Setup impõem isolamento rigoroso entre variantes MSVC 14.52 e MinGW 15.1.0, removendo arquivos temporários/símbolos de depuração (`.pdb`) e redistribuíveis redundantes do pacote final.
- **Logs Locais de Diagnóstico:** Diagnósticos de execução são gravados estritamente de forma local em `%LOCALAPPDATA%\EisenPo\logs\file_eisenpo_*.log`, sem transmissão externa.

> [!NOTE]
> **Escopo de Segurança vs. Maturidade para Decisões Críticas ("AS IS"):** Esta Política de Segurança trata da segurança de execução local do software e **não certifica adequação ou maturidade definitiva do aplicativo como instrumento único para decisões profissionais, acadêmicas, contratuais ou cronogramas de engenharia/obras juridicamente vinculantes**. O **EisenPo** destina-se ao uso como ferramenta computacional auxiliar (fornecido **"NO ESTADO EM QUE SE ENCONTRA" ("AS IS")** na extensão permitida por lei), sujeito a falhas humanas e eventuais defeitos no código ou nos algoritmos; resultados críticos devem ser conferidos de forma independente e não substituem engenheiro ou arquiteto legalmente habilitado (`ART/CREA` ou `RRT/CAU`), preservando as garantias legais irrenunciáveis ([`README.md`](README.md#ptbr), [EULA Oficial](source/assets/eisenhower/EULA/EULA_pt_BR.txt) e GNU AGPLv3 Seções 15–16).

</details>

---

## <a id="enus"></a>🇺🇸 English (US)

<details>
<summary>Click to expand / collapse the policy in English</summary>

# Security Policy

**Version:** `2026.12.1.0`;  
**Date:** `December 1, 2026`.

## 1. Supported Versions

Security reviews and updates focus on the current release line:

| Version | Supported |
|:---:|:---:|
| `v2026.12.x` | :white_check_mark: |
| `< v2026.12` | :x: |

---

## 2. Reporting a Vulnerability

We take local data integrity, stability, and application security in **EisenPo** seriously and transparently.

If you believe you have discovered a potential security vulnerability (such as malformed-file parsing errors when importing `.json`, `.csv`, `.xlsx`, `.pdf`, or `.ics` files, memory safety defects, unsafe path handling in linked files, or local SQLite storage isolation flaws):

1. **Do NOT disclose security vulnerabilities publicly through GitHub issues or open discussions.**
2. Report the vulnerability privately via **GitHub Security Advisories** in the repository's [Security tab](https://github.com/fernandoncidade/EisenPo_cpp/security/advisories/new) or contact the maintainer directly via email (`linceu_lighthouse@outlook.com`).
3. Please include:
   - Detailed description of the vulnerability found;
   - Reproducible steps and, where applicable, a sanitized sample input file (`.json`, `.csv`, `.xlsx`, `.pdf`, `.ics`);
   - Estimated impact on local application workflows or the automated test suite (`tests/`);
   - Suggested mitigations or patches, if available.

### Timeframes & Response Process
- The maintainer will make best-effort attempts to acknowledge and assess reports in a timely manner, reflecting the strictly voluntary and personal maintenance of this project (without a commercial SLA).
- Once verified and remediated, a release update and coordinated disclosure will be published where applicable.

---

## 3. Core Architectural Security Commitments

- **100% Autonomous, Local & Offline at Runtime:** The entire **EisenPo** ecosystem (Eisenhower Matrix, Pomodoro, Feynman, Agenda, and Gantt & 4D BIM) executes locally on the user's workstation, storing data inside `%LOCALAPPDATA%\EisenPo` (`tarefas.json`, `eula_acceptance.json`, `listas.db`, `eisenpo_gantt.db`, local configs, and logs). The running executable has zero telemetry, zero user accounts, and zero remote server communication. *(Transparent audit note: optional HTTP API sources under `source/modules/gantt/Gantt/api/` are gated off by default via `-DEISENPO_ENABLE_GANTT_HTTP_API=OFF`, excluded from default builds, and hardened to `127.0.0.1` loopback with mandatory Bearer authentication and zero hardcoded tokens if explicitly compiled.)*
- **Atomic Local Persistence & Embedded SQLite:** `UnifiedTaskStore`, layout, and configuration writers rely on atomic `QSaveFile` commits to prevent corruption during crashes or power interruptions, and local Agenda (`listas.db`) and Gantt (`eisenpo_gantt.db`) relational data stay inside local SQLite databases.
- **Explicit User Action for Linked Files:** When attaching external files to Eisenhower tasks or Feynman study topics, only local paths are stored and external files are opened solely upon explicit user click/command through standard OS handlers.
- **Strict Runtime Toolchain Isolation (MSVC x64 vs. MinGW-w64 x64):** CMake deployment scripts (`copy_msvc_runtime.cmake`, `copy_mingw_runtime.cmake`, `prune_optional_root_runtime_dlls.cmake`, `qt.conf`) and Inno Setup scripts enforce clean isolation between MSVC 14.52 and MinGW 15.1.0 flavors while pruning temporary files/debug symbols (`.pdb`) and redundant redistributables from the final package.
- **Local Diagnostic Logs:** Runtime diagnostics are written strictly locally to `%LOCALAPPDATA%\EisenPo\logs\file_eisenpo_*.log` without external transmission.

> [!NOTE]
> **Security Scope vs. Critical Decision Maturity ("AS IS"):** This Security Policy covers local software execution security and **does not certify definitive adequacy or maturity of the application as a sole instrument for legally binding professional, academic, contractual, or engineering project schedules**. **EisenPo** is intended as an auxiliary computational tool supplied **"AS IS"** to the extent permitted by law, subject to human flaws and possible defects in code and algorithms; critical outputs must be independently verified and do not replace a legally licensed engineer or architect (`ART/CREA` or `RRT/CAU`), preserving non-waivable statutory warranties ([`README.md`](README.md#enus), [Official EULA](source/assets/eisenhower/EULA/EULA_en_US.txt), and GNU AGPLv3 Sections 15–16).

</details>