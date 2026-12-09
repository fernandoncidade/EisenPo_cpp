// SPDX-License-Identifier: AGPL-3.0-only
#pragma once

class QListWidget;

namespace source {
class EisenhowerMatrixApp;
}

namespace source::InterfaceCore::MostrarMenuContextoModules {

bool is_completed_list(source::EisenhowerMatrixApp *app, QListWidget *list);

}  // namespace source::InterfaceCore::MostrarMenuContextoModules
