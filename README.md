# Dawn Beyond Death

> *You are an Angel of Light who wakes up dead — and inexplicably alive again. The only path forward is through.*

A third-person narrative action game built in Unreal Engine 5. You play as Auren, an Angel of Light navigating a world consumed by darkness — tracking down the being who caused it, a former companion who refused to die.

---

## Overview

| | |
|---|---|
| **Engine** | Unreal Engine 5.7 |
| **Platform** | Windows (primary) |
| **Architecture** | C++ core systems · Blueprint for content (levels, VFX, UI, animations) |
| **Status** | In development — Ashen Rise greybox, core systems wired |

---

## Story

Auren and Soren were Angels of Light — companions. When death came for Soren, he refused it. He consumed darkness to survive, became The Hollow, and took the world with him. Auren tried to stop him, failed, and was consumed.

The game begins with Auren's resurrection. It is unexplained and unearned.

Auren moves through four regions toward a confrontation he cannot win. The story is told through Soren's sparse dialogue, Echo memories of Auren's own past, and the state of the world itself. There are no cutscenes, no text logs, no collectible notes.

---

## Characters

| Character | Description |
|---|---|
| **Auren** | Player character. Winged Angel of Light. Silent. His light illuminates the world and drives enemy behavior. |
| **Soren** | Antagonist. Former Angel consumed by darkness. Intelligent, certain, personal. Not a monster — someone who made a specific choice. |
| **Corrupts** | Former Angels still carrying a remnant of light. Can be destroyed or purified via Beam. |
| **Lurkers** | Fully consumed Angels. Fast, fragile, light-reactive. Repelled by Auren's light, attack when it drops. |

---

## World — Four Regions

| Region | Description |
|---|---|
| **Ashen Rise** | Resurrection site. First encounters with Lurkers and Corrupts. Auren begins here with no context. |
| **Veilwood** | Dense, occluded. Soren's influence heaviest here. Echo memories begin surfacing. |
| **Cathedral of Silence** | Auren learns the full truth of his death through his own Echo memories. |
| **The Breaking Dawn** | Final confrontation with Soren. The fight cannot be won by force. |

---

## Core Systems

### Light
Auren's defining mechanic. Light drains passively and from enemy proximity. Determines enemy behavior, movement speed, and ability availability.

- **Above 60%** — enemies repelled, full speed, Beam available
- **Below 25%** — enemies attracted, movement slowed, Beam locked

Visualised as a screen-edge vignette (post-process material driven by `MPC_WorldState`). Auren also emits world light via Lumen — the world literally darkens as his Light drops.

### Abilities
| Input | Ability | Description |
|---|---|---|
| Left Mouse / RT | **Pulse** | Radial burst of light. Damages and repels all nearby enemies. Short cooldown. |
| Right Mouse (hold) / LT | **Beam** | Sustained directed beam. Damages targeted enemy. Drains Light while active. Holding on a Corrupt triggers purification instead of destruction. |

### Death System
Every death changes the world state. Cause of death is recorded. An Echo spawns replaying Auren's prior behavior. Death is not punishment — it is revelation.

### Grace System
Authored moments where something helps Auren that he did not earn. Fires on conditions (region time, proximity, death count). Not gamified. No UI. No achievement. Just what happens.

### Repentance
A behaviour float tracking how Auren has played — destroy vs. purify, reckless vs. careful. Drives the ending and world state. Never shown as a stat.

---

## Controls

| Action | Keyboard | Controller |
|---|---|---|
| Move | WASD | Left Stick |
| Look | Mouse | Right Stick |
| Jump | Space | A / Cross |
| Sprint | Left Shift | Left Shoulder |
| Pulse | Left Mouse | Right Trigger |
| Beam (hold) | Right Mouse | Left Trigger |
| Interact | E | Right Shoulder |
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
│       ├── Characters/       # AurenCharacter, EnemyCharacterBase, LurkerCharacter, CorruptCharacter
│       ├── Components/       # DeathSystemComponent, GraceComponent, EchoComponent, RepentanceComponent, DawnLightComponent
│       └── Interfaces/       # IInteractable (shrines, grace points, echoes)
├── GDD.md                    # Full Game Design Document
├── STORY.md                  # Narrative document
├── .gitattributes            # Git LFS configuration for binary assets
└── .gitignore                # UE5 generated file exclusions
```

---

## Getting Started

### Requirements
- Unreal Engine 5.7
- Visual Studio 2022+ (with C++ game development workload)
- Git with Git LFS installed

### Setup
```bash
git clone https://github.com/JosephDriedger/DawnBeyondDeath
cd DawnBeyondDeath
git lfs pull
```

Open `Dawn_Beyond_Death/Dawn_Beyond_Death.uproject` in Unreal Engine 5.7.

If prompted to rebuild C++ modules, click **Yes**.

---

## Design Pillars

1. **Death Reveals Truth** — Every death surfaces something hidden. Death is not punishment.
2. **Grace Interrupts Systems** — Something helps Auren he did not earn, at least once per region.
3. **You Cannot Perfect Yourself** — Light drains passively. The final fight cannot be won. Self-reliance always falls short.
4. **The World Reflects the Soul** — The environment, enemies, and ending respond to how the player played.
