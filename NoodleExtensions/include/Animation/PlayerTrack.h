#pragma once
#include "tracks/Animation/Track.h"
#include "UnityEngine/Transform.hpp"
#include "UnityEngine/MonoBehaviour.hpp"
#include "custom-types/macros.hpp"
#include "NELogger.h"

#include "beatsaber-hook/safeptr.hpp"
#include "beatsaber-hook/arrayw.hpp"
#include "beatsaber-hook/listw.hpp"
#include "beatsaber-hook/stringw.hpp"

#include "GlobalNamespace/PauseController.hpp"
#include "tracks/Animation/GameObjectTrackController.hpp"
#include <unordered_map>

enum struct PlayerTrackObject;

DECLARE_CLASS_CODEGEN(TrackParenting, PlayerTrack, UnityEngine::MonoBehaviour) {
  DECLARE_CTOR(ctor);
  DECLARE_INSTANCE_METHOD(void, Update);
  DECLARE_INSTANCE_METHOD(void, OnDestroy);

  void UpdateDataOld();

  uint64_t lastCheckedTime = 0;

public:
  static PlayerTrack* Create(PlayerTrackObject object);
  static void AssignTrack(TrackW track, PlayerTrackObject object);

  static std::unordered_map<PlayerTrackObject, safe_ptr<PlayerTrack*, true>> const& GetPlayerTracks() {
    return playerTracks;
  }

private:
  static std::unordered_map<PlayerTrackObject, safe_ptr<PlayerTrack*, true>> playerTracks;
  PlayerTrackObject trackObject;

  Tracks::GameObjectTrackController* trackController;
  TrackW track;
  NEVector::Vector3 startPos;
  NEVector::Quaternion startRot;
  NEVector::Quaternion startLocalRot;
  NEVector::Vector3 startScale;
  UnityEngine::Transform* origin;
  safe_ptr<GlobalNamespace::PauseController*> pauseController;

  void OnDidPauseEvent();
  void OnDidResumeEvent();
};