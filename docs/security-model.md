# Modelo de Segurança e Resiliência / Security Model — EisenPo

<p align="center">
  <b>Selecione o idioma / Select language:</b><br>
  <a href="#ptbr">🇧🇷 Português (BR)</a> | <a href="#enus">🇺🇸 English (US)</a>
</p>

---

## <a id="ptbr"></a>🇧🇷 Português (BR)

<details>
<summary>Clique para expandir / recolher o modelo de segurança em português</summary>

# EisenPo — Modelo de Segurança, Integridade de Dados e Resiliência

**Versão:** `2026.12.1.0`;  
**Data:** `1 de dezembro de 2026`;  
**Autor:** Fernando Nillsson Cidade.  

---

## 1. Princípios de Segurança e Garantias Arquiteturais

O **EisenPo** é projetado para execução autônoma em estações de trabalho Windows, ambientes acadêmicos e fluxos de produtividade individuais com cinco garantias estruturais:

1. **Soberania Local e Operação Offline em Tempo de Execução:** Todo o processamento da Matriz de Eisenhower, Pomodoro, Feynman, Agenda e Gantt & BIM 4D ocorre localmente na máquina do usuário sem envio de telemetria, criação de contas em nuvem ou solicitações HTTP externas. *(Observação de auditoria: os fontes opcionais em [`source/modules/gantt/Gantt/api/`](../source/modules/gantt/Gantt/api/HttpServer.cpp) ficam isolados atrás da opção `-DEISENPO_ENABLE_GANTT_HTTP_API=OFF`, não sendo compilados nem ligados a `Qt6::Network` por padrão; caso habilitados, restringem-se a `127.0.0.1` com autenticação Bearer obrigatória gerada via `QRandomGenerator::system()`.)*
2. **Persistência Atômica Segura (`QSaveFile`):** A gravação de tarefas (`UnifiedTaskStore`), preferências de layout (`layout.json`) e arquivos de configuração utiliza commits atômicos via `QSaveFile`, reduzindo drasticamente o risco de arquivos truncados em quedas de energia.
3. **Integridade Transacional em SQLite (`listas.db` e `eisenpo_gantt.db`):** Os bancos de dados locais da Agenda e do Gantt & BIM 4D utilizam SQLite embarcado via driver oficial `qsqlite.dll` do Qt 6.12.0 com migrações versionadas de esquema.
4. **Proteção Algorítmica contra Ciclos e Corrupção Lógica:** O motor de Caminho Crítico (`CpmEngine` no módulo Gantt) executa verificação preventiva de dependências circulares antes da ordenação topológica DAG, impedindo loops infinitos em redes malformadas.
5. **Empacotamento Binário Limpo e Isolado (MSVC x64 vs. MinGW-w64 x64):** Scripts CMake (`cmake/copy_msvc_runtime.cmake`, `cmake/copy_mingw_runtime.cmake`, `cmake/prune_optional_root_runtime_dlls.cmake`, `cmake/qt.conf.in`) e instaladores Inno Setup garantem carregamento local estrito do runtime correspondente (`Microsoft.VC145.CRT` ou `mingw1510_64`), eliminando colisões de DLLs cruzadas, removendo símbolos `*.pdb`, drivers SQL/imagem/QML/TLS não utilizados e redistribuíveis externos redundantes (`vc_redist.x64.exe`).

---

## 2. Superfície de Ataque e Modelo de Ameaças

| Vetor Potencial | Nível de Risco | Medida de Mitigação Implementada |
|---|:---:|---|
| **Importação de Arquivos Malformados (`.json`, `.csv`, `.xlsx`, `.pdf`, `.ics`)** | Médio | Análise defensiva de documentos importados com tratamento de erros na camada de serviços (`arq_06_abrir_arquivo.cpp`, `CsvExchangeService`), preservando dados existentes antes de substituir o estado ativo. |
| **Vínculos Externos de Arquivos (Eisenhower e Feynman)** | Baixo | Apenas o caminho informado explicitamente pelo usuário é salvo; o programa nunca realiza varreduras automáticas em disco e só abre o arquivo mediante clique explícito do usuário via `QDesktopServices` / shell do Windows. |
| **Dependências Circulares em Cronogramas Gantt** | Baixo | Verificação preventiva de ciclos em grafo direcionado acíclico (DAG) antes do cálculo Forward/Backward Pass do `CpmEngine`. |
| **API HTTP Opcional Isolada (`Gantt/api/`)** | Baixo (Controlado) | `HttpServer` e `RestApiController` são excluídos da compilação padrão via `EISENPO_ENABLE_GANTT_HTTP_API=OFF` (sem `Qt6::Network` por padrão), com bind restrito a `127.0.0.1`, CORS `http://127.0.0.1`, Bearer token obrigatório e zero tokens hardcoded em `SecurityService`. |
| **Falhas em Bancos Locais SQLite e Preferências** | Baixo | Escrita atômica via `QSaveFile` em JSONs principais (`tarefas.json`, `layout.json`), permissões graváveis isoladas em `%LOCALAPPDATA%\EisenPo` e logs cronológicos locais sem envio externo (`LogManager`). |
| **Corrupção ou Exposição de Símbolos / Runtimes na Distribuição** | Baixo | Scripts de deploy limpo removem `*.pdb`, `vc_redist*.exe`, plugins não utilizados (`qopensslbackend`, drivers SQL externos, `iconengines`, `qml`) e impõem `qt.conf` com busca local restrita a `plugins/` e `translations/`. |

---

## 3. Recomendações de Segurança Operacional ao Usuário

- Realize backups periódicos do diretório `%LOCALAPPDATA%\EisenPo` ou exporte cópias em `.json` / `.xlsx` para projetos importantes.
- Ao importar planilhas `.xlsx`, `.csv`, `.pdf` ou cronogramas de fontes externas, confira os vínculos e conteúdos antes de incorporar ao cronograma principal.
- Utilize sempre a edição oficial da [Microsoft Store (`9MW96RN044TT`)](https://apps.microsoft.com/detail/9MW96RN044TT), releases verificadas do repositório oficial ou suas próprias compilações a partir do código-fonte público.

---

## 4. Distinção Entre Segurança de Software e Confiabilidade de Planejamento ("AS IS")

As medidas descritas neste documento dizem respeito à segurança operacional da aplicação em execução local e **não representam certificação para uso definitivo em cronogramas contratuais, obras civis ou obrigações regulatórias críticas**. O **EisenPo** é fornecido como ferramenta computacional auxiliar **"NO ESTADO EM QUE SE ENCONTRA" ("AS IS")** na máxima extensão legal, sujeito a limitações e eventuais falhas humanas nos algoritmos de agendamento, cálculo de caminho crítico (CPM), calendários e sincronização, não substituindo revisão independente nem engenheiro ou arquiteto legalmente habilitado (`ART/CREA` ou `RRT/CAU`), preservadas as garantias irrenunciáveis do consumidor ([`README.md`](../README.md#ptbr) e [EULA Oficial](../source/assets/eisenhower/EULA/EULA_pt_BR.txt)).

</details>

---

## <a id="enus"></a>🇺🇸 English (US)

<details>
<summary>Click to expand / collapse security model in English</summary>

# EisenPo — Security Model, Data Integrity & Resilience

**Version:** `2026.12.1.0`;  
**Date:** `December 1, 2026`;  
**Author:** Fernando Nillsson Cidade.  

---

## 1. Security Principles & Architectural Guarantees

**EisenPo** is built for autonomous execution on Windows workstations, academic environments, and personal productivity workflows around five core structural guarantees:

1. **Local Sovereignty & Offline Runtime:** All processing across the Eisenhower Matrix, Pomodoro, Feynman, Agenda, and Gantt & 4D BIM executes strictly on the local workstation with zero telemetry, zero cloud accounts, and zero outbound HTTP traffic. *(Audit note: optional API sources under [`source/modules/gantt/Gantt/api/`](../source/modules/gantt/Gantt/api/HttpServer.cpp) are gated off by default via `-DEISENPO_ENABLE_GANTT_HTTP_API=OFF`, neither compiled nor linked to `Qt6::Network` by default; if explicitly enabled, binding is locked to `127.0.0.1` with mandatory `QRandomGenerator::system()` Bearer auth.)*
2. **Atomic Persistence (`QSaveFile`):** Task storage (`UnifiedTaskStore`), layout state (`layout.json`), and configuration writers commit via atomic `QSaveFile` replacements, preventing partial writes or truncated files on crash or power loss.
3. **Embedded Transactional SQLite (`listas.db` & `eisenpo_gantt.db`):** Agenda and Gantt & 4D BIM relational stores use embedded local SQLite via Qt 6.12.0's `qsqlite.dll` with schema versioning.
4. **DAG Cycle & Logic Guards:** The Gantt Critical Path Method solver (`CpmEngine`) checks predecessor graphs for circular dependencies prior to topological traversal, preventing infinite loops on malformed schedules.
5. **Clean Isolated Binary Packaging (MSVC x64 vs. MinGW-w64 x64):** CMake deployment scripts (`cmake/copy_msvc_runtime.cmake`, `cmake/copy_mingw_runtime.cmake`, `cmake/prune_optional_root_runtime_dlls.cmake`, `cmake/qt.conf.in`) and Inno Setup installers enforce strict isolation between `Microsoft.VC145.CRT` and `mingw1510_64` DLLs, pruning debug `*.pdb` files, unused SQL/image/QML/TLS plugins, and redundant external redistributables (`vc_redist.x64.exe`).

---

## 2. Attack Surface & Threat Model

| Threat Vector | Risk Level | Implemented Mitigation |
|---|:---:|---|
| **Malformed Import Files (`.json`, `.csv`, `.xlsx`, `.pdf`, `.ics`)** | Medium | Defensive parsing with error reporting in import services (`arq_06_abrir_arquivo.cpp`, `CsvExchangeService`), keeping active state intact if validation fails. |
| **External File Attachments (Eisenhower & Feynman)** | Low | Only explicitly chosen local paths are stored; the application performs zero filesystem crawling and opens attachments solely upon explicit user click via `QDesktopServices` / Windows shell. |
| **Circular Schedule Dependencies** | Low | DAG cycle detection intercepts circular links prior to `CpmEngine` forward/backward scheduling passes. |
| **Isolated Optional HTTP API (`Gantt/api/`)** | Low (Hardened) | `HttpServer` and `RestApiController` are excluded from default builds via `EISENPO_ENABLE_GANTT_HTTP_API=OFF` (dropping `Qt6::Network` by default), locked to `127.0.0.1`, restricted CORS `http://127.0.0.1`, mandatory Bearer auth, and zero hardcoded tokens in `SecurityService`. |
| **Local SQLite & Preference State Corruption** | Low | Atomic `QSaveFile` replacement for primary JSON state, isolated `%LOCALAPPDATA%\EisenPo` storage, and local chronological logs (`LogManager`) with zero remote reporting. |
| **Deployment Symbol / Cross-Toolchain Leakage** | Low | Deployment scripts prune `*.pdb`, `vc_redist*.exe`, unused plugins (`qopensslbackend`, extra SQL drivers, `iconengines`, `qml`), and lock Qt lookup to local `qt.conf` (`plugins/`, `translations/`). |

---

## 3. Operational Security Practices for Users

- Back up `%LOCALAPPDATA%\EisenPo` periodically or export `.json` / `.xlsx` archives for critical plans.
- Inspect third-party `.xlsx`, `.csv`, `.pdf`, or `.ics` schedules prior to importing them into active projects.
- Install only official [Microsoft Store (`9MW96RN044TT`)](https://apps.microsoft.com/detail/9MW96RN044TT) packages, verified repository installers, or binaries built directly from source.

---

## 4. Software Security vs. Planning Reliability ("AS IS")

The controls documented here address local application execution security and **do not certify definitive suitability for legally binding contractual schedules, engineering works, or regulated compliance commitments**. **EisenPo** is supplied as an auxiliary computational tool **"AS IS"** to the extent permitted by law, subject to human limitations and possible defects in scheduling logic, Critical Path calculations, calendars, or cross-module sync; critical outputs must be independently verified and do not replace a licensed engineer or architect (`ART/CREA` or `RRT/CAU`), preserving non-waivable statutory rights ([`README.md`](../README.md#enus) and [Official EULA](../source/assets/eisenhower/EULA/EULA_en_US.txt)).

</details>
