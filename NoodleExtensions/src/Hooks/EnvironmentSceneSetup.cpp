#include "beatsaber-hook/api.hpp"
#include "beatsaber-hook/members.hpp"
#include "beatsaber-hook/types.hpp"
#include "beatsaber-hook/utils.hpp"
#include "beatsaber-hook/hooking.hpp"

#include "GlobalNamespace/EnvironmentSceneSetup.hpp"

#include "UnityEngine/Shader.hpp"

#include "Zenject/DiContainer.hpp"
#include "NECaches.h"
#include "NEHooks.h"

using namespace GlobalNamespace;

MAKE_HOOK_MATCH(EnvironmentSceneSetup_InstallBindings, &EnvironmentSceneSetup::InstallBindings, void,
                EnvironmentSceneSetup* self) {
  EnvironmentSceneSetup_InstallBindings(self);

  if (!Hooks::isNoodleHookEnabled()) return;

  static int const _trackLaneYPositionPropertyId = UnityEngine::Shader::PropertyToID("_TrackLaneYPosition");

  UnityEngine::Shader::SetGlobalFloat(_trackLaneYPositionPropertyId, -1000000.0f);
}

void InstallEnvironmentSceneSetupHooks() {
  INSTALL_HOOK(NELogger::Logger, EnvironmentSceneSetup_InstallBindings);
}

NEInstallHooks(InstallEnvironmentSceneSetupHooks);