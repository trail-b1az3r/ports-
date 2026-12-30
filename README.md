# ports-

Beat Saber **1.47.0** (`1.47.0_38915`, Quest) ports of the bsq-ports mapping mods:

| Folder | Mod version | Upstream | Based on |
|---|---|---|---|
| `CustomJSONData/` | 0.25.0 | [bsq-ports/CustomJSONData](https://github.com/bsq-ports/CustomJSONData) | `main` @ `e1dc756` + 1.45.3 port (`ce81b84`) |
| `Tracks/` | 2.6.0 | [bsq-ports/Tracks](https://github.com/bsq-ports/Tracks) | `v1.45.3` @ `208cd9f` + version bump (`34c11ff`) |
| `NoodleExtensions/` | 1.7.0 | [bsq-ports/NoodleExtensions](https://github.com/bsq-ports/NoodleExtensions) | `v1.45.3` @ `68178da` |
| `Chroma/` | 2.11.0 | [bsq-ports/Chroma](https://github.com/bsq-ports/Chroma) | `v1.45.3` @ `4a0af13` |
| `Sombrero/` | 0.2.0 | [Fernthedev/Sombrero-quest](https://github.com/Fernthedev/Sombrero-quest) | `version/v0_2_0` @ `6956d93`, headers only |

Each folder keeps its upstream license. Upstream had no 1.47.0 branches when this port was made.
Fixes that landed on the upstream 1.40.8 branches since the commits above are not included.

## Status

All four build against `bs-cordl 4700.0.1` / `beatsaber-hook 10.1.0` with NDK r30 and QPM2.
**Not yet tested on a headset.**

Things to check in game:

- `BurstSliderGameNoteController::ManualUpdate` (chains): 1.47.0 moved part of the collider sizing
  from `SetBigCuttableColliderSize` into this method. Noodle replaces the method, so it now does that
  only on Noodle maps. On those, check that chain links cut normally.
- 1.47.0 has its own queue for note cut sounds, on top of the one in NoodleExtensions. Check hit
  sounds on dense Noodle maps.
- CustomJSONData passes the `LoadLightshow(..., ignoreColorEvents, ignoreRotationLoopCount)`
  arguments by copying them from `BeatmapLightEventConverterNoConvert`, falling back to `false`.
  If default-lightshow lighting looks wrong on v2/v3 maps, look there first.
- CustomJSONData's hook catch handler logs and aborts on uncaught exceptions
  (beatsaber-hook 9 dropped the helper that rethrew them into il2cpp).
- The NoodleExtensions and Chroma 1.45.3 branches this is based on are upstream work in progress.

## Building

Requirements: [qpm2](https://github.com/QuestPackageManager/QPM.CLI), CMake, Ninja, PowerShell, and,
for Tracks, Rust with the `aarch64-linux-android` target and `cargo-ndk`.

Build in this order. Sombrero, CustomJSONData 0.25.0 and Tracks 2.6.0 aren't on the QPM2 registry, so
each one is installed into the local qpm2 cache before building the next.

```bash
cd Sombrero && qpm2 qpkg --no-build && qpm2 install -p sombrero.qpkg && cd ..
```

```bash
cd CustomJSONData && qpm2 ndk resolve -d && qpm2 restore && qpm2 qpkg --qmod && qpm2 install -p custom-json-data.qpkg && cd ..
```

```bash
cd Tracks && qpm2 ndk resolve -d && qpm2 restore && qpm2 qpkg --qmod && qpm2 install -p tracks.qpkg && cd ..
```

```bash
cd NoodleExtensions && qpm2 ndk resolve -d && qpm2 restore && qpm2 qmod zip && cd ..
```

```bash
cd Chroma && qpm2 ndk resolve -d && qpm2 restore && qpm2 qmod zip && cd ..
```

Each folder then has its `.qmod`. Install CustomJSONData and Tracks along with NoodleExtensions and
Chroma: there is no download link for them yet, so mod managers can't fetch them.
