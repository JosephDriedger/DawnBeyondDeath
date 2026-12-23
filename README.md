# Dawn Beyond Death

> *You are an Angel of Light who wakes up dead — and inexplicably alive again. The only path forward is through.*

A third-person narrative action game built in Unreal Engine 5.8. You play as Auren, an Angel of Light navigating a world consumed by darkness — tracking down the being who caused it, a former companion who refused to die.

---

## Overview

| | |
|---|---|
| **Engine** | Unreal Engine 5.8 |
| **Platform** | Windows (primary) |
| **Architecture** | C++ first (systems, characters, worlds, animation layer) · Blueprint only where it is the better tool |
| **Status** | Playable start to finish and packages to a Windows build: four procedural regions, the abilities, Soren's thread of memories through every region, the three-phase fight and both endings (Purification / Elimination), the dialogue/subtitle/HUD layer and synthesised sound. The Windows version has been playtested by hand and is on [itch.io](https://josephdriedger.itch.io/dawn-beyond-death); see [FINALE.md](docs/FINALE.md), [SOREN.md](docs/SOREN.md) and [AUDIO.md](docs/AUDIO.md) |

---

## Concept Art

Rendered from the game's real character models in Blender (Cycles), posed with the project's own animation toolkit
(`Tools/anim`), and graded in `Tools/concept/post.py`. Full-size images are in [`Concept/`](Concept/).

| | |
|---|---|
| ![Resurrection](Concept/01_key_art_resurrection.png) | ![The Processional Way](Concept/02_processional_way.png) |
| **Resurrection** — Auren wakes in the crater at Ashen Rise | **The Processional Way** — the road north, Lurkers at the edge of his light |
| ![The Four](Concept/03_characters.png) | ![Restoration](Concept/04_restoration.png) |
| **The Four** — Auren, Soren, a Corrupt, a Lurker | **Restoration** — a purified Corrupt's armour turns from violet to gold |
| ![Cathedral of Silence](Concept/05_cathedral_of_silence.png) | ![Veilwood](Concept/06_veilwood.png) |
| **Cathedral of Silence** — the nave and its frozen angels | **Veilwood** — mercy in the bioluminescent dark |

![Breaking Dawn](Concept/07_breaking_dawn.png)
**The Breaking Dawn** — the last terrace

### Soren's memories (see [SOREN.md](docs/SOREN.md))

| | |
|---|---|
| ![The Oath](Concept/08_the_oath.png) | ![Laughing](Concept/09_laughing.png) |
| **The Oath** — two young Angels light the first lantern from each other's light | **Laughing** — the Ember Quarter when it was a street of lit windows |
| ![Teaching](Concept/10_teaching.png) | ![The Sickness](Concept/11_the_sickness.png) |
| **Teaching** — Soren steadies Auren's hand as he holds the Beam at the stars | **The Sickness** — the first black veins at Soren's wrist, and Auren says nothing |

---

## Story

Auren and Soren were Angels of Light — companions. When death came for Soren, he refused it. He consumed darkness to survive, became The Hollow, and took the world with him. Auren tried to stop him, failed, and was consumed.

The game begins with Auren's resurrection. It is unexplained and unearned.

Auren moves through four regions toward a final confrontation he can win, but not without cost. The story is told through Soren's sparse dialogue (text subtitles only — see [DIALOGUE.md](docs/DIALOGUE.md)), Echo memories of Auren's own past, and the state of the world itself. Short in-engine scenes carry the key moments; there are no text logs and no collectible notes.

---

## Characters

| Character | Description |
|---|---|
| **Auren** | Player character. Winged Angel of Light. Silent. His light illuminates the world and drives enemy behavior. |
| **Soren** | Antagonist. Former Angel consumed by darkness. Intelligent, certain, personal. Not a monster — someone who made a specific choice. |
| **Corrupts** | Former Angels still carrying a remnant of light. Can be destroyed or purified via Beam — a purified Corrupt's armour shifts from dark violet to warm gold. |
| **Lurkers** | Fully consumed Angels. Fast, fragile, light-reactive. Repelled by Auren's light, attack when it drops. |

---

## World — Four Regions

All four regions are generated at runtime by C++ (`Source/DawnBeyondDeath/World`): a height field, ground colouring, landmark
generators and encounter lists per region, streamed around the player in 128 m chunks on worker threads. Drop a
`DBDRegionActor` into an empty level (the generated levels live in `Content/Maps/Regions`). Ashen Rise is 3.2 x 3.2 km, Veilwood
3.2 x 3.2 km, the Cathedral precinct 2.4 x 2.4 km and the Breaking Dawn 4 x 2 km.

Each region is a large, explorable space with landmarks, secrets and multiple routes — see [WORLDS.md](docs/WORLDS.md) for the full map plan and scale targets.

| Region | Description |
|---|---|
| **Ashen Rise** | Resurrection site. First encounters with Lurkers and Corrupts. Auren begins here with no context. |
| **Veilwood** | Dense, occluded. Soren's influence heaviest here. Echo memories begin surfacing. |
| **Cathedral of Silence** | Auren learns the full truth of his death through his own Echo memories. |
| **The Breaking Dawn** | The road back, then a three-phase fight with Soren on the Dawn Terrace. Mercy shown along the way decides the ending. |

---

## Core Systems

### Light
Auren's defining mechanic. Light drains passively and from enemy proximity. Determines enemy behavior, movement speed, and ability availability.

- **Above 60%** — enemies repelled, full speed, Beam available
- **Below 25%** — enemies attracted, movement slowed, Beam locked

Visualised as a screen-edge vignette (post-process material driven by `MPC_WorldState`). Auren also emits world light via Lumen — the world literally darkens as his Light drops.

### Abilities
Auren starts with Pulse and is given one more ability per region at a Grace moment ([FINALE.md](docs/FINALE.md) §2).
Each Corrupt he purifies makes Pulse and Beam 5% stronger (up to +50%).

| Input | Ability | Given at | Description |
|---|---|---|---|
| Left Mouse / RB | **Pulse** | Start | Radial burst of light. Damages and repels all nearby enemies. Short cooldown. |
| Right Mouse (hold) / RT | **Beam** | Ashen Rise, the Debris Arch | Sustained directed beam. Damages targeted enemy. Drains Light while active. Holding on a Corrupt triggers purification instead of destruction. |
| Q / B | **Light Step** | Veilwood, the Fork | A short dash; Auren can't be hurt while it lasts. Costs a little Light. |
| F / X | **Sanctum** | Cathedral, the frozen forms | Plants a pillar of light for a few seconds: holy ground, like a shrine — darkness keeps away and Light recharges. |

### Death System
Every death changes the world state. Cause of death is recorded. An Echo spawns replaying Auren's prior behavior. Death is not punishment — it is revelation.

### Grace System
Authored moments where something helps Auren that he did not earn. Fires on conditions (region time, proximity, death count). Not gamified. No UI. No achievement. Just what happens.

### Repentance
A behaviour float tracking how Auren has played — destroy vs. purify, reckless vs. careful. Drives the ending and world state. Never shown as a stat.

---

## Controls

As mapped in `Content/Input/IMC_Default`. In the game they are the **Controls** screen (main menu and pause menu), generated from the same asset.

| Action | Keyboard | Controller |
|---|---|---|
| Move | WASD | Left Stick |
| Look | Mouse | Right Stick |
| Jump | Space | A / Cross |
| Sprint | Left Shift | Left Stick (click) |
| Pulse | Left Mouse | Right Shoulder |
| Beam (hold) | Right Mouse | Right Trigger |
| Light Step | Q | B / Circle |
| Sanctum | F | X / Square |
| Interact | E | Y / Triangle |
| Pause | Escape | Menu |

---

## Project Structure

```
DawnBeyondDeath/
├── Dawn_Beyond_Death/
│   ├── Content/
│   │   ├── Characters/       # Auren, Soren, Corrupt, Lurker — meshes, BPs, animations, materials
│   │   ├── Input/            # Enhanced Input actions and mapping contexts
│   │   ├── Maps/             # One level per region + MainMenu + Persistent
│   │   ├── Materials/        # MPC_WorldState (global Light/Repentance broadcast)
│   │   └── UI/PostProcess/   # M_LightVignette (screen-edge vignette driven by MPC)
│   └── Source/DawnBeyondDeath/
│       ├── Abilities/        # PulseAbility, BeamAbility
│       ├── Anim/             # Native animation layer (UDBDAnimInstance) - locomotion blending, clips, events, no ABPs
│       ├── World/            # Procedural regions: mesh builder, region definitions, chunk streamer, gates
│       ├── Characters/       # AurenCharacter, EnemyCharacterBase, LurkerCharacter, CorruptCharacter
│       ├── Components/       # DeathSystemComponent, GraceComponent, EchoComponent, RepentanceComponent, DawnLightComponent
│       └── Interfaces/       # IInteractable (shrines, grace points, echoes)
├── Concept/                  # Finished concept renders (used on the website)
├── Tools/
│   ├── anim/                 # Animation toolkit: pose maths, gaits, key-pose clips for all four characters, bake to UE, previews
│   ├── world/                # World materials/levels generators and the region fly-through survey tool
│   ├── mac/                  # Mac build script, pipeline and setup guide
│   └── concept/              # Blender scene scripts, post-processing and caption tools
├── docs/                     # Design documents
│   ├── GDD.md                # Full Game Design Document
│   ├── STORY.md              # Narrative document (STORYPATH.md: how the road carries it, SOREN.md: his past)
│   ├── WORLDS.md             # World & map plan — four large explorable regions
│   ├── DIALOGUE.md           # Text-only dialogue / subtitle script (no voice acting)
│   ├── FINALE.md             # The final fight, the abilities and the endings
│   └── …                     # Architecture, audio, enemies, ambushes, presentation, requirements
├── .gitattributes            # Git LFS configuration for binary assets
└── .gitignore                # UE5 generated file exclusions
```

---

## Getting Started

### Requirements
- Unreal Engine 5.8
- Visual Studio 2022+ (with C++ game development workload)
- Git with Git LFS installed

### Testing without touching your mouse
`Tools/world/survey.py` and the `-DBDTest` script runner (`Game/DBDTestHarness`) drive the game headlessly and write screenshots.
They run with `-RenderOffScreen`, so no window opens and the mouse is left alone.

**Always smoke-test through real input**, starting from the main menu (driving Auren directly once hid a bug that made the
game unplayable): `0:help` lists the verbs; the basic run is

```
-DBDTest="4:key=Down;5:key=Enter;14:key=W,3;17.5:log=walked;18:axis=MouseY,0.5,0.4;19:log=looked;21:key=LeftMouseButton;22:key=Escape;23:shotui=pause"
```

`key=` presses a real key through Slate, `axis=` feeds an axis (mouse, sticks) through the controller and the key bindings,
`newgame` presses the menu's New Game. Expect footsteps (`Audio: Step`) and a moved position, the pitch going up, `Audio:
Pulse`, and the pause menu in the screenshot. (Moving the mouse with `mouse=` does nothing off-screen: mouse look reads
raw input from a captured window.)

### Playing it through
`-DBDTest="4:newgame;8:playthrough"` from the main menu plays the whole game with real keys: a scripted player walks
each region's route (`FDBDRegionDef::Route`), through every gate, and the test bot takes the fight with Soren; the run
quits at the menu after the ending. `playthrough=careful` plays someone who knows shrines restore Light (it detours to
them); without it, the player rests only at shrines it walks past. `walk` does one region. The log has a line every 20 s
(`DBDTest WALK` - position, Light, fps, memory, actors), every place it got stuck or could not get past (`BLOCKED`),
every death, and a summary per region.

### Profiling
`Tools/perf/perf.ps1` runs the whole tour (main menu, a sprint through each region, teleport hops, the finale fight)
hidden at 1920x1080 and prints a summary per scenario; `-Only ash_run` runs one, and
`py -3 Tools/perf/csvstats.py <file.csv> --spikes 5` shows what filled the five worst frames. Underneath, the CSV
profiler runs from the same script runner: `exec=csvprofile_start` and `exec=csvprofile_stop` write a file to
`Saved/Profiling/CSV`. Run at 1920x1080 (`-ResX=1920 -ResY=1080`) and move through the world with real keys, e.g.
`-DBDTest="12:exec=csvprofile_start;12.5:key=LeftShift,45;12.6:key=W,45;58:exec=csvprofile_stop;60:quit"`. Besides the
engine's own columns (`FrameTime`, `GameThreadTime`, `Exclusive/GameThread/*`, `RHI/DrawCalls`), the region's work shows
as `DBD/GameThread/CommitChunk`, `SpawnEncounters`, `EnsureGroundAt`, `BlockingBuild`, `UnloadChunk`, `ShadowCasters` and
`RegionTick`. The file repeats its header at the end with every column that appeared (read that one), and a chunk whose
encounters take over 8 ms to spawn is logged (`DBDRegion: chunk (x,y) took N ms`).

### Playtest commands
Press the backtick key (`) in a running game to open the console, then:

| Command | Does |
|---|---|
| `DBDGoto Ashen|Veil|Cathedral|Dawn` | Loads that region with the abilities Auren would have by then |
| `DBDTp <x> <y>` | Moves Auren to that spot (metres from the region centre; ground is found for you) |
| `DBDUnlockAll` | Beam, Light Step and Sanctum |
| `DBDRefill` | Full Light and health |
| `DBDMercy <purified> <destroyed>` | Decides which ending the run earns (more purified = Purification) |

Where to look: everything the ending leans on is on the road, in story order ([STORYPATH.md](docs/STORYPATH.md)). Soren's
memories: Ashen Rise (13, 430, where the road crosses the Ember Quarter's fountain plaza), Veilwood (0, -1000 the first
Lantern Clearing; 22, 0 the clearing below the Titan), the Cathedral (870, -6, the plaza's west steps). The Cathedral's
Echoes: the Chapter House (572, 0), the Passing Door (400, -4), before the altar (212, -14). `DBDGoto Dawn` then walk
east to the Dawn Terrace for the fight. See [SOREN.md](docs/SOREN.md) and [FINALE.md](docs/FINALE.md). A test walk logs every beat (`DBDStory: beat`) and
every objective it is given (`DBDObjective:`).

### Sound
Every sound is synthesised (no external assets): `Tools/audio/make_audio.py` writes the WAVs, `import_audio.py` imports them to `/Game/Audio`, `Game/DBDAudio` plays them. See [AUDIO.md](docs/AUDIO.md). Master volume is in Settings.

### Setup
```bash
git clone https://github.com/JosephDriedger/DawnBeyondDeath
cd DawnBeyondDeath
git lfs pull
```

Open `Dawn_Beyond_Death/Dawn_Beyond_Death.uproject` in Unreal Engine 5.8.

If prompted to rebuild C++ modules, click **Yes**.

---

## Design Pillars

1. **Death Reveals Truth** — Every death surfaces something hidden. Death is not punishment.
2. **Grace Interrupts Systems** — Something helps Auren he did not earn, at least once per region.
3. **You Cannot Perfect Yourself** — Light drains passively. The final fight can be won, but the win costs something: what Auren wins depends on the mercy he showed ([FINALE.md](docs/FINALE.md)). Self-reliance always falls short.
4. **The World Reflects the Soul** — The environment, enemies, and ending respond to how the player played.
