#include "beatsaber-hook/api.hpp"
#include "beatsaber-hook/members.hpp"
#include "beatsaber-hook/types.hpp"
#include "beatsaber-hook/utils.hpp"
#include "beatsaber-hook/hooking.hpp"

#include "GlobalNamespace/BombNoteController.hpp"
#include "GlobalNamespace/CuttableBySaber.hpp"

#include "FakeNoteHelper.h"
#include "NEHooks.h"
#include "custom-json-data/CustomBeatmapData.h"

using namespace GlobalNamespace;

MAKE_HOOK_MATCH(BombNoteController_Init, &BombNoteController::Init, void, BombNoteController* self, NoteData* noteData, by_ref<GlobalNamespace::NoteSpawnData const> noteSpawnData) {
  BombNoteController_Init(self, noteData, noteSpawnData);
  if (!Hooks::isNoodleHookEnabled()) return;

  if (!FakeNoteHelper::GetCuttable(noteData)) {
    self->_cuttableBySaber->set_canBeCut(false);
  }
}

void InstallBombNoteControllerHooks() {
  INSTALL_HOOK(NELogger::Logger, BombNoteController_Init);
}
NEInstallHooks(InstallBombNoteControllerHooks);