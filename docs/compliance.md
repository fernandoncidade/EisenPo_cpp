# Conformidade e Verificação / Compliance & Verification — EisenPo

<p align="center">
  <b>Selecione o idioma / Select language:</b><br>
  <a href="#ptbr">🇧🇷 Português (BR)</a> | <a href="#enus">🇺🇸 English (US)</a>
</p>

---

## <a id="ptbr"></a>🇧🇷 Português (BR)

<details>
<summary>Clique para expandir / recolher o documento em português</summary>

# EisenPo — Matriz de Conformidade Regulatória, Open Source e Funcional

**Versão:** `2026.12.1.0`;  
**Data:** `1 de dezembro de 2026`;  
**Autor:** Fernando Nillsson Cidade.  

---

## 1. Conformidade Microsoft Store (MSIX / Políticas v7.20) & Acessibilidade

| Requisito / Política | Evidência no Repositório | Estado |
|---|---|:---:|
| **Manifesto MSIX (Microsoft Store)** | [`library/AppxManifest.xml`](../library/AppxManifest.xml) (`x64`, `MinVersion 10.0.17763.0`, descrição cobrindo todos os 5 módulos; identificadores privados omitidos da documentação) | Documentado |
| **Capacidade Restrita `runFullTrust` (Política 10.6)** | Justificativa Win32 local-first para acesso a arquivos escolhidos pelo usuário ([`licensing.md`](licensing.md#ptbr)) | Documentado |
| **Política de Privacidade Própria (Política 10.5 / ADA 9.b)** | [`privacy-policy.md`](privacy-policy.md#ptbr) e [`source/assets/eisenhower/PRIVACY_POLICY/Privacy_Policy_pt_BR.txt`](../source/assets/eisenhower/PRIVACY_POLICY/Privacy_Policy_pt_BR.txt) declarando independência da Microsoft e divulgação de Error Reporting Data | Documentado |
| **Suporte do Desenvolvedor Independente** | Canal próprio `linceu_lighthouse@outlook.com` + GitHub Issues (sem suporte Microsoft; prazo técnico de 12 meses — Lei nº 9.609/1998) | Documentado |
| **Desinstalação Limpa (Política 10.2.7)** | Remoção limpa via Configurações do Windows / Menu Iniciar, zero serviços residuais em segundo plano; aceite prévio na 1ª execução ([`ui_17_FirstRunEulaDialog.cpp`](../source/ui/ui_17_FirstRunEulaDialog.cpp)) | Documentado |
| **Acessibilidade & Ergonomia** | Recursos nativos de alto contraste (temas Claro/Escuro), atalhos de teclado e interface de baixo ruído cognitivo em `README.md` | Documentado |

---

## 2. Conformidade de Proteção de Dados e Privacidade (LGPD / GDPR)

- **LGPD (Lei nº 13.709/2018) e GDPR:** Todo tratamento de tarefas, agendas SQLite, estudos Feynman, sessões Pomodoro e cronogramas Gantt ocorre estritamente no dispositivo do usuário em `%LOCALAPPDATA%\EisenPo\`, sob custódia exclusiva do titular (execução local solicitada pelo usuário, zero coleta para servidores externos, portabilidade total em `.json`, `.csv`, `.xlsx`, `.pdf` e `.ics`).

---

## 3. Matriz de Conformidade Open Source & Redistribuição Dual-Toolchain

O **EisenPo** atende simultaneamente aos deveres da **GNU AGPLv3** (para todo o código-fonte público e compilações próprias ou de terceiros) e das licenças de componentes de terceiros distribuídos dinamicamente com os binários Windows:

| Componente / Runtime | Licença Upstream | Conformidade Aplicada na Distribuição | Documentos de Referência |
|---|---|---|---|
| **Código-Fonte Próprio (`EisenPo_cpp`)** | **GNU AGPLv3** (`AGPL-3.0-only`) | Arquivo integral verbatim [`LICENSE`](../LICENSE) na raiz e em `source/assets/LICENSES/`; cabeçalhos SPDX em fontes e CMake | [`LICENSE`](../LICENSE), [`licensing.md`](licensing.md#ptbr) |
| **Documentação e Ativos Institucionais Oficiais** | Reserva autoral prospectiva (`Copyright (C) 2025-2026 Fernando Nillsson Cidade`) | Preservada irrevogabilidade da AGPLv3 Seção 2 para commits anteriores; forks usam `-DEISENPO_COMMUNITY_BUILD=ON` com avisos neutros | [`AVISO_DE_COPYRIGHT_E_SINAL_DISTINTIVO_pt_BR.txt`](../source/assets/eisenhower/COPYRIGHT/AVISO_DE_COPYRIGHT_E_SINAL_DISTINTIVO_pt_BR.txt) |
| **Qt 6.12.0** (`Core`, `Gui`, `Widgets`, `Multimedia`, `Sql`; `Network` opcional `OFF`) | **GNU LGPLv3** | Vinculação dinâmica via DLLs separadas + `qt.conf`; direito expresso de substituição/relinkagem (inclusive fora do MSIX) | [`GNU LESSER GENERAL PUBLIC LICENSE Version 3.txt`](../source/assets/LICENSES/GNU%20LESSER%20GENERAL%20PUBLIC%20LICENSE%20Version%203.txt), [`OPEN_SOURCE_SOURCE_OFFER_pt_BR.txt`](../source/assets/LICENSES/OPEN_SOURCE_SOURCE_OFFER_pt_BR.txt) |
| **FFmpeg-n9.0.1** (`avcodec-63`, `avformat-63`, `avutil-61`, `swresample-7`, `swscale-10`, `ffmpegmediaplugin.dll`) | **LGPL v2.1 ou posterior** | DLLs compartilhadas não ofuscadas do Qt 6.12.0 sem `--enable-gpl` nem `--enable-nonfree` | [`FFmpeg_LGPL_BUILD_CONFIGURATION.txt`](../source/assets/LICENSES/FFmpeg_LGPL_BUILD_CONFIGURATION.txt), [`GNU LESSER GENERAL PUBLIC LICENSE Version 2.1.txt`](../source/assets/LICENSES/GNU%20LESSER%20GENERAL%20PUBLIC%20LICENSE%20Version%202.1.txt) |
| **SQLite** (`listas.db`, `eisenpo_gantt.db`, `qsqlite.dll`) | Domínio Público / SQLite Blessing | Banco relacional local embarcado sem restrições proprietárias | [`SQLite Blessing.txt`](../source/assets/LICENSES/SQLite%20Blessing.txt) |
| **MinGW-w64 15.1.0** (`libgcc_s_seh-1.dll`, `libstdc++-6.dll`, `libwinpthread-1.dll`) | GPLv3 + GCC Runtime Exception 3.1 + MinGW-w64 | Implantado apenas na variante MinGW via `cmake/copy_mingw_runtime.cmake` | [`GCC Runtime Library Exception 3.1.txt`](../source/assets/LICENSES/GCC%20Runtime%20Library%20Exception%203.1.txt), [`MinGW-w64 Runtime License.txt`](../source/assets/LICENSES/MinGW-w64%20Runtime%20License.txt) |
| **MSVC 14.52 (`v145`) CRT App-Local** (`msvcp140*.dll`, `vcruntime140*.dll`) | Termos Redistribuíveis Microsoft | Implantado apenas na variante MSVC sem embutir `vc_redist.x64.exe` nos instaladores Inno Setup | [`Microsoft Redistributable Runtime Notice.txt`](../source/assets/LICENSES/Microsoft%20Redistributable%20Runtime%20Notice.txt) |

---

## 4. Critérios de Verificação Funcional e Consistência Documental

- **Sincronização Versão/Documentação:** Auditável externamente via `Version_Compiler_Editor_cpp` cobrindo `README.md`, `OBSERVACAO.md`, `MANUAL.md`, `CONTRIBUTING.md`, `SECURITY.md`, `CODE_OF_CONDUCT.md`, todos os arquivos `docs/*.md`, scripts de empacotamento, manifestos de módulos, `incore_08_exibir_sobre.cpp` e os 24 documentos consolidados em `source/assets/eisenhower/` (14 em `ABOUT/` e 10 documentos legais bilíngues em `CLC/`, `COPYRIGHT/`, `EULA/`, `NOTICES/` e `PRIVACY_POLICY/`).
- **Validação dos Catálogos Bilíngues & Suíte CTest:** Traduções compiladas via `lrelease.exe` / `Version_Compiler_Editor_cpp` gerando `.qm` sincronizados para `eisenpo`, `pomodoro`, `feynman`, `agenda` e `gantt`, validadas junto aos 9 executáveis de teste em `tests/` (`ctest --preset suite-mingw-release` e `suite-msvc-release`).
- **Verificações Funcionais dos Algoritmos do Cronograma (`CpmEngine` / `WorkCalendar`):**
  - Detecção de ciclos em grafo de predecessoras antes da ordenação topológica DAG;
  - Progresso físico Pomodoro $\leftrightarrow$ Gantt avançando em degraus exatos `(ciclos_concluídos / ciclos_estimados) × 100%` (sem incremento inicial arbitrário de 10%);
  - Feriados móveis calculados pelo algoritmo de Meeus/Jones/Butcher em 18 países configuráveis;
  - Sincronização bidirecional e exclusão segura coordenada entre Matriz de Eisenhower, Pomodoro, Feynman, Agenda e Gantt.

> [!WARNING]
> **Caráter Auxiliar, CREA/CAU e Salvaguarda Legal ("AS IS"):** O cumprimento das diretrizes de distribuição e verificações funcionais descritas neste documento não certifica o **EisenPo** para decisões contratuais juridicamente vinculantes, obras de engenharia ou obrigações regulatórias críticas. A edição comercial paga na Microsoft Store (`9MW96RN044TT`) é regida pelo **EULA Oficial** (que substitui o SALT nos termos do ADA Seção 4.i, com prazo técnico de 12 meses sob a Lei nº 9.609/1998), devendo resultados críticos de cronograma ou engenharia (CPM/BIM 4D) ser sempre validados manualmente por engenheiro ou arquiteto legalmente habilitado (ART/CREA ou RRT/CAU), preservando integralmente o foro do domicílio do consumidor (CDC Art. 101, I) e todos os direitos irrenunciáveis (CDC e Diretivas UE 2019/770, 2011/83/UE e 2024/2853 Art. 15).

</details>

---

## <a id="enus"></a>🇺🇸 English (US)

<details>
<summary>Click to expand / collapse compliance in English</summary>

# EisenPo — Regulatory, Open Source & Functional Compliance Matrix

**Version:** `2026.12.1.0`;  
**Date:** `December 1, 2026`;  
**Author:** Fernando Nillsson Cidade.  

---

## 1. Microsoft Store Compliance (MSIX / Policies v7.20) & Accessibility

| Requirement / Policy | Repository Evidence | Status |
|---|---|:---:|
| **MSIX Manifest (Microsoft Store)** | [`library/AppxManifest.xml`](../library/AppxManifest.xml) (`x64`, `MinVersion 10.0.17763.0`, description covering all 5 modules; private identifiers omitted from docs) | Documented |
| **Restricted Capability `runFullTrust` (Policy 10.6)** | Local-first Win32 rationale for standard Windows user-selected file dialogs ([`licensing.md`](licensing.md#enus)) | Documented |
| **Independent Privacy Policy (Policy 10.5 / ADA 9.b)** | [`privacy-policy.md`](privacy-policy.md#enus) and [`source/assets/eisenhower/PRIVACY_POLICY/Privacy_Policy_en_US.txt`](../source/assets/eisenhower/PRIVACY_POLICY/Privacy_Policy_en_US.txt) stating non-coverage by Microsoft and Error Reporting Data disclosure | Documented |
| **Independent Developer Support** | Direct developer support (`linceu_lighthouse@outlook.com` + GitHub Issues; no Microsoft support; 12-month technical term — Law No. 9.609/1998) | Documented |
| **Clean Uninstallation (Policy 10.2.7)** | Clean removal via Windows Settings / Start Menu with zero residual background services; explicit first-run clickwrap ([`ui_17_FirstRunEulaDialog.cpp`](../source/ui/ui_17_FirstRunEulaDialog.cpp)) | Documented |
| **Accessibility & Ergonomics** | Built-in high-contrast Light/Dark themes, keyboard shortcuts, and low-friction cognitive UI documented in `README.md` | Documented |

---

## 2. Privacy & Data Protection Compliance (LGPD / GDPR)

- **LGPD (Brazilian Law No. 13.709/2018) & GDPR:** All task, SQLite agenda, Feynman note, Pomodoro timer, and Gantt schedule processing stays strictly local on disk inside `%LOCALAPPDATA%\EisenPo\`, under sole user custody (user-requested local execution, zero remote collection to external servers, full portability across `.json`, `.csv`, `.xlsx`, `.pdf`, and `.ics`).

---

## 3. Open-Source & Dual-Toolchain Redistribution Compliance Matrix

**EisenPo** honors both **GNU AGPLv3** obligations (across public source code and its own or third-party builds) and upstream third-party licenses redistributed in Windows runtime packages:

| Component / Runtime | Upstream License | Applied Distribution Compliance | Reference Documents |
|---|---|---|---|
| **Project Source Code (`EisenPo_cpp`)** | **GNU AGPLv3** (`AGPL-3.0-only`) | Full verbatim [`LICENSE`](../LICENSE) in root & `source/assets/LICENSES/`; SPDX headers across C++ and CMake files | [`LICENSE`](../LICENSE), [`licensing.md`](licensing.md#enus) |
| **Documentation & Official Institutional Assets** | Prospective copyright reservation (`Copyright (C) 2025-2026 Fernando Nillsson Cidade`) | Irrevocability of prior AGPLv3 commits preserved (Section 2); forks use `-DEISENPO_COMMUNITY_BUILD=ON` with neutral notices | [`COPYRIGHT_AND_DISTINCTIVE_SIGN_NOTICE_en_US.txt`](../source/assets/eisenhower/COPYRIGHT/COPYRIGHT_AND_DISTINCTIVE_SIGN_NOTICE_en_US.txt) |
| **Qt 6.12.0** (`Core`, `Gui`, `Widgets`, `Multimedia`, `Sql`; optional `Network` `OFF`) | **GNU LGPLv3** | Shared-library deployment + `qt.conf`; explicit library replacement/relinking rights (including outside MSIX) | [`GNU LESSER GENERAL PUBLIC LICENSE Version 3.txt`](../source/assets/LICENSES/GNU%20LESSER%20GENERAL%20PUBLIC%20LICENSE%20Version%203.txt), [`OPEN_SOURCE_SOURCE_OFFER_en_US.txt`](../source/assets/LICENSES/OPEN_SOURCE_SOURCE_OFFER_en_US.txt) |
| **FFmpeg-n9.0.1** (`avcodec-63`, `avformat-63`, `avutil-61`, `swresample-7`, `swscale-10`, `ffmpegmediaplugin.dll`) | **LGPL v2.1 or later** | Unobfuscated Qt 6.12.0 shared DLLs built without `--enable-gpl` or `--enable-nonfree` | [`FFmpeg_LGPL_BUILD_CONFIGURATION.txt`](../source/assets/LICENSES/FFmpeg_LGPL_BUILD_CONFIGURATION.txt), [`GNU LESSER GENERAL PUBLIC LICENSE Version 2.1.txt`](../source/assets/LICENSES/GNU%20LESSER%20GENERAL%20PUBLIC%20LICENSE%20Version%202.1.txt) |
| **SQLite** (`listas.db`, `eisenpo_gantt.db`, `qsqlite.dll`) | Public Domain / SQLite Blessing | Embedded local relational storage without proprietary restrictions | [`SQLite Blessing.txt`](../source/assets/LICENSES/SQLite%20Blessing.txt) |
| **MinGW-w64 15.1.0** (`libgcc_s_seh-1.dll`, `libstdc++-6.dll`, `libwinpthread-1.dll`) | GPLv3 + GCC Runtime Exception 3.1 + MinGW-w64 | Deployed strictly in MinGW builds via `cmake/copy_mingw_runtime.cmake` | [`GCC Runtime Library Exception 3.1.txt`](../source/assets/LICENSES/GCC%20Runtime%20Library%20Exception%203.1.txt), [`MinGW-w64 Runtime License.txt`](../source/assets/LICENSES/MinGW-w64%20Runtime%20License.txt) |
| **MSVC 14.52 (`v145`) App-Local CRT** (`msvcp140*.dll`, `vcruntime140*.dll`) | Microsoft Redistributable Terms | Deployed strictly app-local in MSVC builds without embedding `vc_redist.x64.exe` in Inno Setup installers | [`Microsoft Redistributable Runtime Notice.txt`](../source/assets/LICENSES/Microsoft%20Redistributable%20Runtime%20Notice.txt) |

---

## 4. Functional & Documentary Verification Criteria

- **Version/Docs Sync:** Managed externally via `Version_Compiler_Editor_cpp` spanning `README.md`, `OBSERVACAO.md`, `MANUAL.md`, `CONTRIBUTING.md`, `SECURITY.md`, `CODE_OF_CONDUCT.md`, all `docs/*.md` files, packaging scripts, module manifests, `incore_08_exibir_sobre.cpp`, and all 24 consolidated files under `source/assets/eisenhower/` (14 in `ABOUT/` plus 10 bilingual compliance files across `CLC/`, `COPYRIGHT/`, `EULA/`, `NOTICES/`, and `PRIVACY_POLICY/`).
- **Bilingual Catalog & CTest Verification:** Compiled via `lrelease.exe` / `Version_Compiler_Editor_cpp` into synchronized `.qm` binaries for `eisenpo`, `pomodoro`, `feynman`, `agenda`, and `gantt`, verified alongside all 9 test targets in `tests/` (`ctest --preset suite-mingw-release` and `suite-msvc-release`).
- **Algorithmic & Workflow Checks (`CpmEngine` / `WorkCalendar`):**
  - Predecessor cycle interception prior to DAG topological sort;
  - Exact Pomodoro-to-Gantt physical progress stepping `(completed_cycles / target_cycles) × 100%` (no arbitrary 10% initial bump);
  - Movable holidays computed via the Meeus/Jones/Butcher algorithm across 18 configurable countries;
  - Bidirectional sync and coordinated protected deletion across Eisenhower Matrix, Pomodoro, Feynman, Agenda, and Gantt.

> [!WARNING]
> **Auxiliary Nature, CREA/CAU & Statutory Safeguard ("AS IS"):** Satisfying packaging policies and functional checks does not certify **EisenPo** for legally binding construction contracts, engineering works, or regulated compliance. The official paid commercial edition on the Microsoft Store (`9MW96RN044TT`) is governed by the author's **Official EULA** (superseding SALT under ADA Section 4.i, with a 12-month technical validity term under Law No. 9.609/1998), and critical CPM/4D BIM outputs must always be verified independently under a licensed engineer or architect (ART/CREA or RRT/CAU), preserving the consumer's domicile venue (CDC Art. 101, I) and non-waivable statutory consumer rights (CDC and EU Directives 2019/770, 2011/83/EU, and 2024/2853 Art. 15).

</details>
