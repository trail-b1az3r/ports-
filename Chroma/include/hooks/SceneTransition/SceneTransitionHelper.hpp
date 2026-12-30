#pragma once

#include "custom-json-data/CustomBeatmapData.h"
#include "custom-json-data/CustomBeatmapSaveDatav3.h"

#include "GlobalNamespace/EnvironmentInfoSO.hpp"
#include "GlobalNamespace/BeatmapKey.hpp"
#include "GlobalNamespace/OverrideEnvironmentSettings.hpp"
#include "songcore/SongLoader/CustomBeatmapLevel.hpp"

namespace Chroma {
class SceneTransitionHelper {
public:
  static void Patch(SongCore::SongLoader::CustomBeatmapLevel* beatmapLevel, GlobalNamespace::BeatmapKey key, GlobalNamespace::EnvironmentInfoSO* environment);
  static void Patch(SongCore::SongLoader::CustomBeatmapLevel* beatmapLevel, GlobalNamespace::BeatmapKey key, GlobalNamespace::EnvironmentInfoSO* environment, GlobalNamespace::OverrideEnvironmentSettings*& overrideEnvironmentSettings);
  static bool BasicPatch(SongCore::SongLoader::CustomBeatmapLevel* beatmapLevel, GlobalNamespace::BeatmapKey key, GlobalNamespace::EnvironmentInfoSO* environment);
};
} // namespace Chroma