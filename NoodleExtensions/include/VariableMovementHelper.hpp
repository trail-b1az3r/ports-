#pragma once

#include "Animation/NoodleMovementDataProvider.hpp"

#include "tracks/VariableMovementHelper.hpp"

// default to NoodleMovementDataProvider
using VariableMovementW = VariableMovementWrapper<NoodleExtensions::NoodleMovementDataProvider>;