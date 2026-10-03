# Dawn Beyond Death — How the code is organised

The principles the C++ follows (and the places where it still does not). Read this before adding a system.

## 1. Principles

| Principle | What it means here | Where to see it |
|---|---|---|
| **One reason to change** | A class does one job. Systems are components (`UDawnLightComponent`, `UGraceComponent`, `UDeathSystemComponent`), abilities are components, sound is `DBDAudio`, the look of glow/palette is `DBDAssets`. | `Source/DawnBeyondDeath/{Abilities,Components,Game}` |
| **Say it once** | Anything used in more than one place has one home: asset paths and glow helpers in `Game/DBDAssets`, cutscene authoring helpers in `Game/DBDCutBuilders.h`, sound loading in `UDBDAudioLibrary`. | `DBDAssets::MakeGlow`, `DBDPalette::Gold` |
| **Data, not code, for tuning** | Numbers a designer would change are `UPROPERTY(EditAnywhere)` on the class (footstep strides on `UAurenFeedbackComponent`, the Spitter's interval and range, the bolt's speed and damage), so they change in the Blueprint without a rebuild. Region content (nests, shrines, memories, traces) is data in `FDBDRegionDef`, not logic. | `AAurenCharacter.h` "Tuning", `World/DBDRegion_*.cpp` |
| **Open for extension** | New content is a new entry, not a new `if`: a memory is one script in `DBDMemories::Build` + one `MemoryVignettes.Add`; a keepsake is a new `EDBDKeepsake` kind; a sound is a function in `make_audio.py` + a `DBDAudio::Play` call. A Spitter is a flag on `ALurkerCharacter`, not a copy of it. | `DBDMemories.cpp`, `DBDKeepsakeTypes.h`, `ENEMIES.md` |
| **Fail soft** | Missing optional assets (sounds, overlay materials) log and are skipped; the game runs without them. Systems that need another (`Cast<UDBDGameInstance>`) check for null. | `UDBDAudioLibrary::Get`, `DBDAssets::Make*` |
| **No hidden global state** | No `static` caches of UObjects (they go stale after a level change and crashed packaged builds - see the `region travel` note in `FINALE.md`'s history); shared objects live in subsystems with `UPROPERTY` ownership. | `UDBDAudioLibrary` |
| **Dev tools stay out of the game** | Cheat commands (`DBDGoto`, `DBDTp`, ...) are empty in Shipping; the test harness is driven only by `-DBDTest=` on the command line. | `AurenCharacter.cpp` (end), `Game/DBDTestHarness` |
| **Plan before code** | A new area gets a short design doc first: `STORY`, `WORLDS`, `DIALOGUE`, `FINALE`, `SOREN`, `AUDIO`, `ENEMIES`. | `*.md` at the repo root |

## 2. Layers

```
Game/        game flow & presentation: game mode/instance, HUD, dialogue, story director, cutscene player, finale, memories, audio, test harness
Characters/  Auren, Soren, Lurker (+ Spitter), Corrupt; the shared base (health, restoration overlay)
Abilities/   Pulse, Beam, Light Step, Sanctum - components on Auren
Components/  Light, Grace, Death, Repentance, Echo - the game's resources, independent of any one character
World/       the procedural regions (definitions + streaming), traces, arena, triggers
Anim/        the native animation layer (clips baked from Tools/anim)
```
Lower layers do not know the higher ones: components know nothing of the HUD; the HUD listens to delegates.
`Game/DBDAudio` is a leaf everyone may call.

## 3. Conventions

- **Unity build:** helpers in an anonymous namespace need names unique across the module (a duplicate silently breaks the build).
- **Asset paths** are spelled once (`DBDAssets`) or, for a single use, next to it with a comment.
- **Never load Blueprints from a constructor** (Niagara has not finished initialising; it crashed a packaged build). Load at spawn.
- **Line endings differ by file** (some CRLF, most LF). Keep each file's own; a script that edits by search/replace must match it.
- **Nothing heavy in one frame:** streaming commits two chunks a frame and spawns one chunk's encounters a frame; assets a
  region's encounters need are loaded on arrival (`ADBDRegionActor::PreloadEncounterAssets`), not at the first spawn;
  enemies past `RestDistance` stop ticking. A new kind of encounter goes into the preload; a "start" that can be called
  twice (an ability, a loop sound) checks that it is not already running. Measure with the CSV profiler (README, "Profiling").
- **Tests** are headless: `-DBDTest="t:verb=args;..."` (`0:help` prints every verb; a new verb is one entry in the table in `DBDTestHarness.cpp`), always through a hidden launcher with `-RenderOffScreen -nosound -nocursor`.

## 4. Known deviations (honest list)

- `AAurenCharacter` still owns movement, interaction, death/respawn and ability input. (Footsteps moved to `UAurenFeedbackComponent`, 2026-10-02.)
- Health lives on `ADBDCharacterBase` because Soren and the enemies (who share no closer base) are worn down by it and Pulse/Beam hit any `ADBDCharacterBase`. Auren inherits it but never loses any: his `ApplyDamage` spends Light. `IsAlive()` also asks the Death system, so it is right for him too (before 2026-10-03 it always said yes for Auren).
- Region-specific materials (`MI_<Region>_*`) are still spelled at their single point of use. (The shared glow, crack and restore materials all go through `DBDAssets` since 2026-10-02.)
