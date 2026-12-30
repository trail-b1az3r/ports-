#include "NELogger.h"
#include "beatsaber-hook/api.hpp"
#include "beatsaber-hook/members.hpp"
#include "beatsaber-hook/types.hpp"
#include "beatsaber-hook/utils.hpp"
#include "beatsaber-hook/hooking.hpp"

#include "GlobalNamespace/SliderController.hpp"

#include "FakeNoteHelper.h"
#include "NEHooks.h"
#include "custom-json-data/CustomBeatmapData.h"

using namespace GlobalNamespace;

MAKE_HOOK_MATCH(SetSaberAttraction, &SliderController::SetSaberAttraction, void, SliderController* self, bool saberAttraction) {
  if (!Hooks::isNoodleHookEnabled()) return SetSaberAttraction(self, saberAttraction);
  if(FakeNoteHelper::GetAttractableArc(self->_sliderData) && saberAttraction) {
    SetSaberAttraction(self, saberAttraction);
  }
}

void InstallFakeSliderControllerHooks() {
  INSTALL_HOOK(NELogger::Logger, SetSaberAttraction);
}
NEInstallHooks(InstallFakeSliderControllerHooks);