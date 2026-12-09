// SPDX-License-Identifier: AGPL-3.0-only
#include "source/modules/feynman/Feynman/utils/CaminhoPersistenteUtils.hpp"
#include "source/utils/CaminhoPersistenteUtils.hpp"

namespace source::plugin::Feynman::utils {

QString obter_caminho_persistente()
{
    return source::utils::obter_caminho_persistente();
}

}  // namespace source::plugin::Feynman::utils
