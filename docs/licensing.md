# Licenciamento e Esclarecimento Comercial / Licensing & Commercial Model — EisenPo

<p align="center">
  <b>Selecione o idioma / Select language:</b><br>
  <a href="#ptbr">🇧🇷 Português (BR)</a> | <a href="#enus">🇺🇸 English (US)</a>
</p>

---

## <a id="ptbr"></a>🇧🇷 Português (BR)

<details>
<summary>Clique para expandir / recolher o documento de licenciamento em português</summary>

# EisenPo — Licenciamento, Termos de Código Aberto e Esclarecimento Comercial

**Versão:** `2026.12.1.0`;  
**Data:** `1 de dezembro de 2026`;  
**Licença do Código-Fonte:** GNU Affero General Public License v3 (GNU AGPLv3, SPDX `AGPL-3.0-only`);  
**Autor e Detentor dos Direitos Autorais:** Fernando Nillsson Cidade.  

---

## 1. Visão Geral do Modelo de Duplo Licenciamento

O **EisenPo** adota um modelo transparente de **Duplo Licenciamento** que concilia as liberdades do software livre copyleft forte para o código-fonte público com a comercialização **PAGA** oficial na Microsoft Store e a reserva autoral prospectiva sobre documentação, identidade visual e ativos institucionais oficiais:

| Componente | Licença / Regime | Usos Permitidos e Fronteiras |
|---|---|---|
| **Código-Fonte Público (Repositório Completo)** | [GNU AGPLv3 (`AGPL-3.0-only`)](../LICENSE) | 100% Livre para uso, estudo, compilação (`MSVC` ou `MinGW`), modificação, criação de forks e redistribuição sob termos copyleft estritos da GNU AGPLv3 (`AGPL-3.0-only`), preservada a proteção do sinal distintivo `"EisenPo"` (Seção 7(e) e LPI Art. 195). |
| **Documentação, Identidade Visual e Ativos Oficiais (`docs/`, manuais, `source/assets/eisenhower/`)** | Copyright (C) 2025-2026 Fernando Nillsson Cidade — Todos os Direitos Reservados *(Prospectivo)* | Preservada a irrevogabilidade dos commits anteriores já publicados sob GNU AGPLv3 (Seção 2), manuais, identidade visual e documentos institucionais oficiais ficam prospectivamente reservados ao titular. Forks e compilações independentes devem compilar com `-DEISENPO_COMMUNITY_BUILD=ON` para exibir avisos comunitários neutros sem os ativos oficiais da Loja. |
| **Binários Compilados por Terceiros (via Código)** | GNU AGPLv3 (`AGPL-3.0-only`) | Totalmente livres para compilar, empacotar e redistribuir sob exclusiva responsabilidade do compilador (com aviso neutro comunitário), cumprindo integralmente a AGPLv3 (inclusive Seção 13 caso habilite `-DEISENPO_ENABLE_GANTT_HTTP_API=ON` com exposição em rede) e as atribuições LGPL aplicáveis. |
| **Binário Comercial Oficial PAGO (Microsoft Store / Instaladores do Autor)** | [EULA Oficial](../source/assets/eisenhower/EULA/EULA_pt_BR.txt) + [CLC](../source/assets/eisenhower/CLC/CLC_pt_BR.txt) | Edição comercial **PAGA** pré-compilada e assinada pelo autor na [Microsoft Store (`9MW96RN044TT`)](https://apps.microsoft.com/detail/9MW96RN044TT). Este EULA **substitui** o SALT (ADA Seção 4.i), fixa validade técnica de **12 meses** (Lei nº 9.609/1998) e proíbe revenda comercial não autorizada ou apropriação de sinal distintivo, preservando direitos LGPL sobre DLLs e garantias consumeristas. |
| **Bibliotecas de Terceiros (`Qt 6.12.0`, `FFmpeg-n9.0.1`, `SQLite`, `MinGW-w64`, `MSVC CRT`)** | LGPLv3 / LGPLv2.1+ / Domínio Público / GPLv3+GCC Exception / Microsoft Redistributable | Distribuídas em conformidade estrita com suas licenças upstream ([`THIRD_PARTY_COMPONENT_NOTICES.txt`](../source/assets/LICENSES/THIRD_PARTY_COMPONENT_NOTICES.txt)). |

---

## 2. Direitos de Código Aberto (GNU AGPLv3 — `AGPL-3.0-only`)

Todo o código-fonte público do **EisenPo** — abrangendo o host da Matriz de Eisenhower (`source/app/`, `source/services/`, `source/ui/`, `source/models/`, `source/utils/`, `main.cpp`), os quatro módulos nativos integrados (`source/modules/pomodoro/`, `feynman/`, `agenda/` e `gantt/`), os catálogos de tradução (`source/language/`), a suíte de testes (`tests/`) e os scripts CMake (`CMakeLists.txt`, `cmake/`, `CMakePresets.json`, `tests/CMakeLists.txt`) — está licenciado exclusivamente sob a **GNU Affero General Public License v3 (GNU AGPLv3, identificador SPDX `AGPL-3.0-only`)**, com cabeçalho `// SPDX-License-Identifier: AGPL-3.0-only` nos arquivos de fonte e `# SPDX-License-Identifier: AGPL-3.0-only` nos scripts CMake:

```text
EisenPo — Organizador de Tarefas, Estudos e Foco
Copyright (C) 2025-2026 Fernando Nillsson Cidade

Este programa é um software livre: você pode redistribuí-lo e/ou modificá-lo estritamente sob os termos da versão 3 da GNU Affero General Public License conforme publicada pela Free Software Foundation (SPDX: AGPL-3.0-only).

Este programa é distribuído na esperança de que seja útil, mas SEM QUALQUER GARANTIA; sem mesmo a garantia implícita de COMERCIALIZAÇÃO ou ADEQUAÇÃO A UM DETERMINADO FIM. Veja a GNU Affero General Public License para mais detalhes.

Você deve ter recebido uma cópia verbatim da GNU Affero General Public License junto com este programa (LICENSE / source/assets/LICENSES/GNU AFFERO GENERAL PUBLIC LICENSE Version3.txt). Se não, veja em: <https://www.gnu.org/licenses/>.
```

---

## 3. Separação entre Código-Fonte (`AGPL-3.0-only`), Documentação e Compilações Comunitárias

Alinhado à diretriz de proteção patrimonial e de identidade do projeto:

1. **Irrevogabilidade de Commits Anteriores (GNU AGPLv3 Seção 2):** Todos os commits e versões anteriormente publicados sob a GNU AGPLv3 permanecem irrevogavelmente licenciados sob a GNU AGPLv3 nos termos de sua Seção 2.
2. **Reserva Autoral Prospectiva:** A documentação técnica (`docs/`, `MANUAL.md`), ícones/identidade visual e os textos institucionais oficiais da edição Microsoft Store em `source/assets/eisenhower/` passam a vigorar prospectivamente sob **Copyright (C) 2025-2026 Fernando Nillsson Cidade — Todos os direitos reservados**, não sendo autorizada sua reutilização por terceiros para simular publicação oficial da Loja ou confundir usuários finais.
3. **Compilações Independentes / Forks (`-DEISENPO_COMMUNITY_BUILD=ON`):** Ao compilar o projeto de forma independente, utilize `-DEISENPO_COMMUNITY_BUILD=ON` no CMake. Esse modo omite os textos institucionais proprietários da Microsoft Store no deploy e ativa avisos comunitários neutros em `OpcoesSobre`, `SobreDialog` e no diálogo de primeira execução (`FirstRunEulaDialog`), mantendo os textos de licenças open source (`source/assets/LICENSES/`) e o respeito aos avisos de `Qt 6.12.0` (`LGPLv3`) e `FFmpeg-n9.0.1` (`LGPLv2.1+`).
4. **Sinal Distintivo (LPI Art. 195 / AGPLv3 Seção 7(e)):** O nome `"EisenPo"` constitui sinal distintivo em uso (sem alegação de registro concedido no INPI), protegido contra concorrência desleal e apropriação indevida.

---

## 4. Fronteira entre Compilações Independentes e o Pacote Comercial Pago do Autor

1. **Compilações Próprias a partir do Código-Fonte:** Qualquer pessoa ou organização pode clonar o repositório, auditar o código, compilar com **MSVC 14.52 (`v145`)** ou **MinGW-w64 (`GCC 15.1.0`)** via `CMakePresets.json` e redistribuir suas próprias compilações, desde que cumpra a **GNU AGPLv3 (`AGPL-3.0-only`)** (incluindo fornecimento do código-fonte correspondente, inclusive sob a **Seção 13** caso ative a API HTTP opcional `-DEISENPO_ENABLE_GANTT_HTTP_API=ON` para usuários remotos em rede, e preservação dos avisos de terceiros).
2. **Pacote Comercial Oficial Pago na Microsoft Store (`9MW96RN044TT`) e Substituição do SALT:** O pacote pré-compilado e assinado pelo autor na Microsoft Store (modalidade **PAGA**) e instaladores oficiais são regidos pelo **[EULA Oficial](../source/assets/eisenhower/EULA/EULA_pt_BR.txt)** e pelo **[Esclarecimento de Licenciamento Comercial — CLC](../source/assets/eisenhower/CLC/CLC_pt_BR.txt)**. Nos termos da **Seção 4.i do Microsoft Store App Developer Agreement (ADA)**, o EULA Oficial **substitui integralmente** os Termos de Licença Padrão da Microsoft Store (SALT), harmonizando-se com as garantias legais consumeristas e eliminando qualquer atrito entre a Seção 3.b do SALT e a LGPL. Na primeira inicialização, o modal **clickwrap** ([`ui_17_FirstRunEulaDialog.cpp`](../source/ui/ui_17_FirstRunEulaDialog.cpp)) assegura ciência prévia nos termos do **CDC Art. 46**.
3. **Preservação Integral de Direitos LGPL e Procedimento em MSIX:** Nenhuma cláusula do EULA ou CLC restringe direitos garantidos por licenças open source de terceiros — incluindo o direito sob **LGPLv3 / LGPLv2.1+** de substituir ou revincular bibliotecas compartilhadas compatíveis do **Qt 6.12.0** e **FFmpeg-n9.0.1**, bem como engenharia reversa estritamente limitada à depuração de modificações nessas bibliotecas LGPL. Diante da verificação de integridade do pacote MSIX (`uap10:PackageIntegrity Enforcement="on"`), o destinatário pode desempacotar ou copiar o aplicativo para diretório local fora do contêiner MSIX (ou compilar o código `AGPL-3.0-only`) para substituir diretamente as DLLs ([`OPEN_SOURCE_SOURCE_OFFER_pt_BR.txt`](../source/assets/LICENSES/OPEN_SOURCE_SOURCE_OFFER_pt_BR.txt)).

---

## 5. Checklist de Conformidade e Submissão Microsoft Store (MSIX / Partner Center)

Este checklist resume o mapeamento documental alinhado ao manifesto MSIX e às **Políticas da Microsoft Store (v7.20)** e **ADA**:

| Item do Partner Center | Status Documental / Referência no Repositório | Observação Operacional |
|---|---|---|
| **Identidade MSIX e Certificado** | Manifesto em `library/AppxManifest.xml` (`x64`, `MinVersion 10.0.17763.0`, `uap10:PackageIntegrity Enforcement="on"`) | Identidade de pacote privada e certificado do publicador omitidos da documentação pública por segurança; `<Description>` cobre todos os 5 módulos (Matriz de Eisenhower, Pomodoro, Feynman, Agenda e Gantt & BIM 4D). |
| **Modalidade Comercial & Conta (Política 10.14 / DSA)** | Edição comercial **PAGA** (`9MW96RN044TT`) | Avaliar/manter enquadramento de perfil **Company / Trader** no Partner Center para comercialização contínua de software profissional (Gantt/BIM 4D) e conformidade com o **DSA (UE)** e **ADA Seção 2 e 6**. |
| **Categoria (Obrigatório)** | Sugerido: *Produtividade* / *Educação* | Configurar na seção *Propriedades* do envio. |
| **URL da Política de Privacidade (Política 10.5.1 / ADA 9.b)** | [`docs/privacy-policy.md`](privacy-policy.md#ptbr) e [`Privacy_Policy_pt_BR.txt`](../source/assets/eisenhower/PRIVACY_POLICY/Privacy_Policy_pt_BR.txt) | Aplicativos Win32/`runFullTrust` exigem política própria declarando independência da Microsoft e divulgando eventual coleta pela Loja de **Error Reporting Data / App Analytics** no Partner Center (ADA Seção 9.b). |
| **Site Oficial do Desenvolvedor** | `https://github.com/fernandoncidade/EisenPo_cpp` | Aponta para o repositório oficial do desenvolvedor (distinto da listagem comercial na Store [`9MW96RN044TT`](https://apps.microsoft.com/detail/9MW96RN044TT)). |
| **Suporte ao Cliente** | `linceu_lighthouse@outlook.com` · [GitHub Issues](https://github.com/fernandoncidade/EisenPo_cpp/issues) | **A Microsoft NÃO presta suporte ao cliente para este aplicativo**; o titular oferece assistência complementar durante o prazo de validade técnica de 12 meses (Lei nº 9.609/1998). |
| **Capacidade Restrita (`runFullTrust`)** | `<rescap:Capability Name="runFullTrust" />` | Necessária estritamente por ser aplicativo desktop Win32 em C++ / Qt 6.12.0 com acesso a diálogos padrão de abertura/salvamento local e armazenamento em `%LOCALAPPDATA%\EisenPo`, operando 100% offline (`Qt6::Network` desabilitado por padrão). |
| **Desinstalação Limpa (Política 10.2.7)** | Documentada em `README.md`, `privacy-policy.md` e `EULA` | Remoção integral via **Configurações do Windows → Aplicativos** / Menu Iniciar, sem serviços residentes ou drivers. |
| **Acessibilidade e Ergonomia** | Recursos nativos de UI no aplicativo (temas Claro/Escuro de alto contraste, atalhos de teclado e redução de ruído cognitivo) | *Nota de auditoria:* O documento interno antigo `MS-Store-ADA-v8.9-FINAL-EN.pdf` era o **App Developer Agreement** da Microsoft (hoje substituído pelas versões v8.10/v8.11), não documentação de acessibilidade, tendo sido removido do repositório. |

### Textos Prontos para Preenchimento no Partner Center

- **Justificativa para Capacidade Restrita (`runFullTrust`):**
  > *EisenPo is a native Win32 C++ / Qt 6.12.0 desktop productivity application uniting the Eisenhower Matrix, Pomodoro, Feynman active learning, SQLite-backed Activity Registration, and Gantt & 4D BIM scheduling. It requires `runFullTrust` strictly to run its native Qt Win32 binaries and standard Windows file Open/Save dialogs for local user-selected JSON, CSV, XLSX, PDF, and ICS files. It executes 100% offline with zero background services, zero drivers, zero telemetry, and no active network sockets.*

- **Direitos Autorais e Sinais Distintivos (`pt-BR`, máx. 200 caracteres):**
  > `© 2025-2026 Fernando Nillsson Cidade. Código aberto AGPL-3.0-only; edição oficial Store sob EULA próprio (substitui SALT). Qt (LGPLv3), FFmpeg (LGPLv2.1+), SQLite.` *(163 caracteres)*

- **Sugestão de Palavras-chave (`pt-BR`, até 7 termos — Política 10.1.3):**
  `Matriz de Eisenhower`, `Pomodoro`, `Feynman`, `Gantt`, `Agenda`, `Produtividade`, `Offline`.

---

## 6. Escopo Auxiliar (CREA / CAU), Prazo Técnico e Salvaguarda Legal ("AS IS")

1. **Escopo Auxiliar e Planejamento Gantt / BIM 4D (CREA / CAU):** O **EisenPo** constitui ferramenta computacional auxiliar de produtividade pessoal, estudos e planejamento de cronogramas oficialmente distribuída de forma paga na Microsoft Store (`9MW96RN044TT`). Cálculos de Caminho Crítico (CPM/DAG), folgas livres e totais, calendários laborais, feriados e simulações 4D podem conter imprecisões decorrentes de dados inseridos ou limitações algorítmicas, **não substituindo revisão humana independente nem a responsabilidade técnica de engenheiro ou arquiteto legalmente habilitado com emissão de ART (CREA — Leis nº 5.194/1966 e nº 6.496/1977) ou RRT (CAU — Lei nº 12.378/2010)**.
2. **Prazo de Validade Técnica (Lei nº 9.609/1998, Arts. 7º e 8º):** A versão `2026.12.1.0` possui prazo de validade técnica certo de **12 (doze) meses** contados da data de publicação (`1 de dezembro de 2026`).
3. **Foro e Cláusula de Salvaguarda (BR / UE / EUA):** O titular original não responde por uso ilícito, negligente, omissão de backup ou modificações e compilação de terceiros baseadas no código `AGPL-3.0-only`. Em contratos B2B paritários (CC Art. 421-A), aplica-se teto ao valor pago e foro eleito em São José dos Pinhais/PR; **em relações de consumo, prevalece o foro do domicílio do consumidor (CDC Art. 101, I; CPC Art. 63, §3º; Regulamento UE Bruxelas I-bis Arts. 17–19)** e ficam integralmente preservados os direitos legais irrenunciáveis no Brasil (**CDC Arts. 14, 18, 20, 24, 25, 26 II [90 dias], 46, 49 [7 dias] e 51 I**), na União Europeia (**Diretiva UE 2019/770 [2 anos]**, **Diretiva 2011/83/UE [14 dias]** e **Diretiva UE 2024/2853, Art. 15**) e nos EUA (**UCC Seções 2-316 / 2-719**).

</details>

---

## <a id="enus"></a>🇺🇸 English (US)

<details>
<summary>Click to expand / collapse licensing in English</summary>

# EisenPo — Licensing, Open Source Terms & Commercial Clarification

**Version:** `2026.12.1.0`;  
**Date:** `December 1, 2026`;  
**Source Code License:** GNU Affero General Public License v3 (GNU AGPLv3, SPDX `AGPL-3.0-only`);  
**Author and Copyright Holder:** Fernando Nillsson Cidade.

---

## 1. Dual-Licensing Architecture Overview

**EisenPo** adopts a transparent **Dual-Licensing** framework combining strong-copyleft open-source freedoms for the public codebase with official **PAID** commercial distribution on the Microsoft Store and prospective copyright reservation over technical documentation, visual identity, and official institutional assets:

| Component | License / Regime | Permitted Uses & Boundaries |
|---|---|---|
| **Public Source Code (Full Repository)** | [GNU AGPLv3 (`AGPL-3.0-only`)](../LICENSE) | 100% Free to use, study, inspect, compile (`MSVC` or `MinGW`), modify, fork, and redistribute strictly under GNU AGPLv3 (`AGPL-3.0-only`), reserving distinctive sign protection for `"EisenPo"` (Section 7(e) & Brazilian LPI Art. 195). |
| **Documentation, Visual Identity & Official Assets (`docs/`, manuals, `source/assets/eisenhower/`)** | Copyright (C) 2025-2026 Fernando Nillsson Cidade — All Rights Reserved *(Prospective)* | Fully preserving the irrevocability of prior commits published under GNU AGPLv3 (Section 2), technical manuals, branding, and official Store institutional texts are prospectively reserved to the copyright holder. Independent forks and community builds must compile with `-DEISENPO_COMMUNITY_BUILD=ON` to display neutral community notices without official Store assets. |
| **Third-Party Builds from Source** | GNU AGPLv3 (`AGPL-3.0-only`) | Free to build, package, and redistribute under the builder's own responsibility using neutral community notices, complying fully with AGPLv3 (including Section 13 if `-DEISENPO_ENABLE_GANTT_HTTP_API=ON` is enabled over a network) and applicable LGPL attributions. |
| **Author's Official Paid Binary Package (Microsoft Store / Official Installers)** | [Author's Official EULA](../source/assets/eisenhower/EULA/EULA_en_US.txt) + [CLC](../source/assets/eisenhower/CLC/CLC_en_US.txt) | Official precompiled **PAID** commercial edition signed and published by the author on the [Microsoft Store (`9MW96RN044TT`)](https://apps.microsoft.com/detail/9MW96RN044TT). This EULA **supersedes** Microsoft SALT (ADA Section 4.i), sets a **12-month** technical validity term (Law No. 9.609/1998), and prohibits unauthorized commercial resale or sign hijacking while preserving LGPL library rights and consumer protections. |
| **Third-Party Libraries (`Qt 6.12.0`, `FFmpeg-n9.0.1`, `SQLite`, `MinGW-w64`, `MSVC CRT`)** | LGPLv3 / LGPLv2.1+ / Public Domain / GPLv3+GCC Exception / Microsoft Redistributable | Shipped in strict compliance with upstream terms ([`THIRD_PARTY_COMPONENT_NOTICES.txt`](../source/assets/LICENSES/THIRD_PARTY_COMPONENT_NOTICES.txt)). |

---

## 2. Open Source Rights (GNU AGPLv3 — `AGPL-3.0-only`)

All public **EisenPo** source code — encompassing the Eisenhower Matrix host (`source/app/`, `source/services/`, `source/ui/`, `source/models/`, `source/utils/`, `main.cpp`), all four native compiled productivity modules (`source/modules/pomodoro/`, `feynman/`, `agenda/`, and `gantt/`), translation catalogs (`source/language/`), the automated test suite (`tests/`), and CMake build/deploy scripts (`CMakeLists.txt`, `cmake/`, `CMakePresets.json`, `tests/CMakeLists.txt`) — is licensed exclusively under the **GNU Affero General Public License v3 (GNU AGPLv3, SPDX identifier `AGPL-3.0-only`)**, marked with `// SPDX-License-Identifier: AGPL-3.0-only` across C++/H sources and `# SPDX-License-Identifier: AGPL-3.0-only` across CMake scripts:

```text
EisenPo — Task, Study, and Focus Organizer
Copyright (C) 2025-2026 Fernando Nillsson Cidade

This program is free software: you can redistribute it and/or modify it strictly under the terms of version 3 of the GNU Affero General Public License as published by the Free Software Foundation (SPDX: AGPL-3.0-only).

This program is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License for more details.

You should have received a copy of the GNU Affero General Public License verbatim along with this program (LICENSE / source/assets/LICENSES/GNU AFFERO GENERAL PUBLIC LICENSE Version3.txt). If not, see <https://www.gnu.org/licenses/>.
```

---

## 3. Code (`AGPL-3.0-only`) vs. Documentation Boundary & Community Builds

Aligned with the project's asset and identity protection policy:

1. **Irrevocability of Prior Commits (GNU AGPLv3 Section 2):** All commits and versions previously published under GNU AGPLv3 remain irrevocably governed by GNU AGPLv3 pursuant to Section 2.
2. **Prospective Copyright Reservation:** Technical documentation (`docs/`, `MANUAL.md`), visual branding, and official Store institutional texts under `source/assets/eisenhower/` are prospectively reserved under **Copyright (C) 2025-2026 Fernando Nillsson Cidade — All Rights Reserved** and may not be reused by third parties to simulate an official Microsoft Store release or confuse end users.
3. **Independent Community Builds / Forks (`-DEISENPO_COMMUNITY_BUILD=ON`):** Configure independent source builds with `-DEISENPO_COMMUNITY_BUILD=ON`. This excludes official Store texts from deployment and activates neutral community notices across `OpcoesSobre`, `SobreDialog`, and the first-run dialog (`FirstRunEulaDialog`), while retaining upstream license texts (`source/assets/LICENSES/`) for `Qt 6.12.0` (`LGPLv3`) and `FFmpeg-n9.0.1` (`LGPLv2.1+`).
4. **Distinctive Sign Protection (LPI Art. 195 / AGPLv3 Section 7(e)):** `"EisenPo"` is a distinctive sign in use (without claiming a granted INPI trademark registration), protected against unfair competition and misappropriation.

---

## 4. Boundary Between Independent Source Builds and the Author's Paid Store Package

1. **Independent Builds from Source:** Any individual or organization may clone the repository, audit every file, compile using **MSVC 14.52 (`v145`)** or **MinGW-w64 (`GCC 15.1.0`)** via `CMakePresets.json`, and redistribute derivative builds provided they satisfy **GNU AGPLv3 (`AGPL-3.0-only`)** obligations (including corresponding source availability — triggering **Section 13** if optional `-DEISENPO_ENABLE_GANTT_HTTP_API=ON` is ever enabled over a network — and upstream notices).
2. **Author's Official Paid Microsoft Store Binary (`9MW96RN044TT`) & SALT Supersession:** Precompiled **PAID** packages officially signed and published by the author on the Microsoft Store and official installers are governed by the author's **[Official EULA](../source/assets/eisenhower/EULA/EULA_en_US.txt)** and **[Commercial Licensing Clarification — CLC](../source/assets/eisenhower/CLC/CLC_en_US.txt)**. Pursuant to **Section 4.i of the Microsoft Store App Developer Agreement (ADA)**, this Official EULA **supersedes and replaces** the Microsoft Standard Application License Terms (SALT), aligning with statutory consumer warranties and eliminating any conflict between SALT Section 3.b and LGPL reverse-engineering rights. First-run modal clickwrap ([`ui_17_FirstRunEulaDialog.cpp`](../source/ui/ui_17_FirstRunEulaDialog.cpp)) ensures prior express notice under Brazilian CDC Art. 46.
3. **Full Preservation of LGPL Rights & MSIX Relinking Procedure:** Nothing in the EULA or CLC restricts recipients' rights under open-source third-party licenses — including rights under **LGPLv3 / LGPLv2.1+** to replace or relink compatible shared libraries of **Qt 6.12.0** and **FFmpeg-n9.0.1**, or to reverse engineer strictly to debug modifications to those LGPL libraries. Where MSIX package integrity is enforced (`uap10:PackageIntegrity Enforcement="on"`), recipients may freely unpack or copy the application binaries to a standard local directory outside the MSIX container (or rebuild from `AGPL-3.0-only` source) to swap DLLs directly ([`OPEN_SOURCE_SOURCE_OFFER_en_US.txt`](../source/assets/LICENSES/OPEN_SOURCE_SOURCE_OFFER_en_US.txt)).

---

## 5. Microsoft Store Compliance & Submission Checklist (MSIX / Partner Center)

This checklist summarizes Partner Center metadata aligned with the MSIX manifest and **Microsoft Store Policies (v7.20)** / **ADA**:

| Partner Center Item | Repository Reference / Status | Operational Notes |
|---|---|---|
| **MSIX Identity & Certificate** | Manifest in `library/AppxManifest.xml` (`x64`, `MinVersion 10.0.17763.0`, `uap10:PackageIntegrity Enforcement="on"`) | Private package identity and publisher certificate GUIDs are intentionally omitted from public docs for security; `<Description>` covers all 5 integrated modules (Eisenhower Matrix, Pomodoro, Feynman, Agenda, and Gantt & 4D BIM). |
| **Commercial Tier & Account Type (Policy 10.14 / DSA)** | Paid commercial listing (`9MW96RN044TT`) | Maintain/evaluate **Company / Trader** Partner Center account status for commercial sales of professional scheduling software (Gantt / 4D BIM) under **EU DSA** and **ADA Sections 2 & 6**. |
| **Category (Required)** | Suggested: *Productivity* / *Education* | Configure under *Properties*. |
| **Privacy Policy URL (Policy 10.5.1 / ADA 9.b)** | [`docs/privacy-policy.md`](privacy-policy.md#enus) and [`Privacy_Policy_en_US.txt`](../source/assets/eisenhower/PRIVACY_POLICY/Privacy_Policy_en_US.txt) | Win32/`runFullTrust` desktop apps require an independent privacy policy stating Microsoft non-coverage and disclosing potential Store **Error Reporting Data / App Analytics** via Partner Center (ADA Section 9.b). |
| **Developer Website** | `https://github.com/fernandoncidade/EisenPo_cpp` | Points to the developer's repository — distinct from the commercial Store listing ([`9MW96RN044TT`](https://apps.microsoft.com/detail/9MW96RN044TT)). |
| **Customer Support** | `linceu_lighthouse@outlook.com` · [GitHub Issues](https://github.com/fernandoncidade/EisenPo_cpp/issues) | **Microsoft provides NO customer support for this app**; the author provides complementary assistance during the 12-month technical validity term (Law No. 9.609/1998). |
| **Restricted Capability (`runFullTrust`)** | `<rescap:Capability Name="runFullTrust" />` | Strictly needed because EisenPo is a native Win32 C++ / Qt 6.12.0 desktop app accessing standard Windows file dialogs and `%LOCALAPPDATA%\EisenPo`, running 100% offline (`Qt6::Network` disabled by default). |
| **Clean Uninstallation (Policy 10.2.7)** | Documented in `README.md`, `privacy-policy.md`, and `EULA` | Clean removal via **Windows Settings → Apps** / Start Menu with zero residual background services or drivers. |
| **Accessibility & Ergonomics** | Native in-app ergonomics (high-contrast Light/Dark themes, keyboard shortcuts, low cognitive friction UI) | *Audit note:* The outdated file `MS-Store-ADA-v8.9-FINAL-EN.pdf` was Microsoft's **App Developer Agreement** (superseded by v8.10/v8.11), not accessibility documentation, and has been removed from the repository. |

### Ready-to-Paste Texts for Partner Center

- **Restricted Capability Justification (`runFullTrust`):**
  > *EisenPo is a native Win32 C++ / Qt 6.12.0 desktop productivity application uniting the Eisenhower Matrix, Pomodoro, Feynman active learning, SQLite-backed Activity Registration, and Gantt & 4D BIM scheduling. It requires `runFullTrust` strictly to run its native Qt Win32 binaries and standard Windows file Open/Save dialogs for local user-selected JSON, CSV, XLSX, PDF, and ICS files. It executes 100% offline with zero background services, zero drivers, zero telemetry, and no active network sockets.*

- **Copyright & Distinctive Sign Info (`en-US`, max. 200 chars):**
  > `© 2025-2026 Fernando Nillsson Cidade. Open source under AGPL-3.0-only; official paid Store binary under author EULA (supersedes SALT). Qt (LGPLv3), FFmpeg (LGPLv2.1+), SQLite.` *(175 chars)*

- **Suggested Keywords (`en-US`, up to 7 terms — Policy 10.1.3):**
  `Eisenhower Matrix`, `Pomodoro`, `Feynman`, `Gantt Chart`, `Task Manager`, `Productivity`, `Offline`.

---

## 6. Auxiliary Scope (CREA / CAU), Technical Term & Statutory Safeguard ("AS IS")

1. **Auxiliary Scope & Gantt / 4D BIM Planning (CREA / CAU):** **EisenPo** is an auxiliary computational tool for personal productivity, study, and schedule planning officially distributed as a paid edition on the Microsoft Store (`9MW96RN044TT`). Critical Path Method (CPM/DAG) outputs, free and total float calculations, working calendars, holidays, and 4D simulations may contain inaccuracies arising from user inputs or algorithmic limitations, and **do not replace independent human verification or the technical responsibility of a legally licensed engineer or architect (ART/CREA — Brazilian Laws No. 5.194/1966 & 6.496/1977 — or RRT/CAU — Brazilian Law No. 12.378/2010)**.
2. **Technical Validity Term (Brazilian Law No. 9.609/1998, Arts. 7–8):** Version `2026.12.1.0` carries a **12-month** technical validity term starting from its publication date (`December 1, 2026`).
3. **Venue & Statutory Consumer Safeguard (BR / EU / US):** The original author is not liable for unlawful or negligent use, omission of backups, or third-party modifications/builds derived from the `AGPL-3.0-only` codebase. In parity B2B contracts (Brazilian Civil Code Art. 421-A), liability is capped at the amount paid and venue is elected in São José dos Pinhais/PR; **in consumer contracts, the consumer's domicile venue prevails (CDC Art. 101, I; CPC Art. 63, §3; EU Brussels I-bis Arts. 17–19)** and all non-waivable statutory rights remain protected in Brazil (**CDC Arts. 14, 18, 20, 24, 25, 26 II [90 days], 46, 49 [7 days], and 51 I**), the EU (**Directive 2019/770 [2 years]**, **Directive 2011/83/EU [14 days]**, and **Directive (EU) 2024/2853 Art. 15**), and the US (**UCC Sections 2-316 / 2-719**).

</details>
