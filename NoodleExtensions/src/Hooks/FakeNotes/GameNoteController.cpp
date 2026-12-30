#include "beatsaber-hook/api.hpp"
#include "beatsaber-hook/members.hpp"
#include "beatsaber-hook/types.hpp"
#include "beatsaber-hook/utils.hpp"
#include "beatsaber-hook/hooking.hpp"

#include "GlobalNamespace/GameNoteController.hpp"

#include "FakeNoteHelper.h"
#include "NEHooks.h"
#include "custom-json-data/CustomBeatmapData.h"

using namespace GlobalNamespace;

MAKE_HOOK_MATCH(NoteDidStartJump, &GameNoteController::NoteDidStartJump, void, GameNoteController* self) {
  if (!Hooks::isNoodleHookEnabled()) return NoteDidStartJump(self);

  if (FakeNoteHelper::GetCuttable(self->_noteData)) {
    NoteDidStartJump(self);
  }
}

void InstallGameNoteControllerHooks() {
  INSTALL_HOOK(NELogger::Logger, NoteDidStartJump);
}
NEInstallHooks(InstallGameNoteControllerHooks);