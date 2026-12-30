#pragma once

#include "custom-json-data/CustomBeatmapData.h"

namespace Chroma {
class LegacyEnvironmentRemoval {
public:
  static void Init(CustomJSONData::CustomBeatmapData* customBeatmap);
};
} // namespace Chroma
