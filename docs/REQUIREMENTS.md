# Dawn Beyond Death — Requirements Document

**Engine:** Unreal Engine 5  
**Genre:** Narrative Action / Souls-like  
**Themes:** Grace, Resurrection, Repentance, Transformation  
**Architecture:** C++ core systems; Blueprint for content (levels, VFX, UI)  
**Status:** Pre-production  
**Date:** 2026-04-30

---

## 1. Game Overview

Dawn Beyond Death is a third-person narrative action game. The player controls **Auren**, an Angel of Light who is dead at the start of the game — and inexplicably resurrected. The world is consumed by darkness ruled by **Soren** (The Hollow), a former Angel who refused death and consumed darkness to survive. Auren and Soren were companions before the fall; Soren consumed Auren's light as his first act of becoming The Hollow. That is how Auren died.

Auren's light is simultaneously his health, weapon, and spiritual state. The Lurkers and Corrupts that fill the world are not separate creatures — they are beings Soren consumed. Corrupts still carry a remnant of what they were and can be freed. The game ends in The Breaking Dawn when an unearned dawn breaks across the world. What happens to Soren depends on how Auren played.

---

## 2. Core Design Pillars

| Pillar | Mechanical Expression |
|---|---|
| Death Reveals Truth | Light depletion triggers death sequences that change world state |
| Grace Interrupts Systems | Light is restored by unearned Grace events, not just player action |
| You Cannot Perfect Yourself | Light drains passively; no flawless-run path exists |
| The World Reflects the Soul | Environment lighting and enemy behavior respond to player Light level |

---

## 3. Player — Auren (Angel of Light)

### 3.1 Light System (Core Resource)

The `ULightComponent` (C++) tracks Auren's Light level (0–100). It is the central resource — health, power, and spiritual state unified.

- [ ] Light level range: 0–100 (float), configurable max
- [ ] Passive drain rate configurable per region (darkness zones drain faster)
- [ ] Light level affects:
  - Enemy behavior radius (enemies repelled at high Light, attracted at low Light)
  - World environment response (Lumen/material parameters driven by Light level)
  - Auren's movement speed (reduced below configurable threshold, e.g., <20)
  - Available abilities (Beam locked below configurable threshold)
- [ ] Light at 0 → triggers Death System
- [ ] Light is never restored by killing enemies (only Grace, Repentance shrines, or scripted events)

### 3.2 Player Movement

- [ ] Walk, jog, and run with smooth locomotion blending (`UCharacterMovementComponent`)
- [ ] Jumping with airborne and landing animations
- [ ] Movement speed scales with Light level (full speed at high Light, slowed at low Light)
- [ ] Interaction system: interact key for doors, shrines, Echoes, grace points
- [ ] Input responsive with minimal lag; Enhanced Input System

### 3.3 Combat — Light Abilities

Two abilities, both implemented in C++ as ability components or a lightweight GAS-equivalent:

#### Pulse (Primary)
- [ ] Burst of light emitted radially from Auren
- [ ] Pushes back all darkness enemies within radius (configurable)
- [ ] Deals damage to darkness enemies based on current Light level
- [ ] Costs no Light — it is a defence tool, not a drain
- [ ] Short cooldown (configurable)
- [ ] VFX: radial light burst; Audio: resonant tone

#### Beam (Secondary)
- [ ] Sustained directed beam of light
- [ ] Continuously damages targeted darkness enemy
- [ ] Can purify a Corrupt enemy: if Beam reduces Corrupt enemy to 0 HP, purification sequence fires instead of death
- [ ] Costs Light passively while active (configurable drain rate)
- [ ] Locked when Auren's Light is below configurable threshold (e.g., <25)
- [ ] VFX: focused beam with intensity tied to Light level; Audio: sustained harmonic

### 3.4 Health & Death

- [ ] Auren dies when his Light reaches 0
- [ ] No separate health value — Light is the only vital resource
- [ ] Death → Death System sequence fires → respawn at region resurrection point
- [ ] Grace restores partial Light on respawn (configurable amount, never full)

---

## 4. Enemy — Darkness

Two enemy archetypes, both derived from a shared `ADarknessEnemy` base class (C++).

### 4.1 Shared Darkness Enemy Behavior

- [ ] Perceive player via sight and Light level (brighter Auren = detected at greater range)
- [ ] Darkness enemies are **repelled** when Auren's Light is above configurable threshold (e.g., >60)
- [ ] Darkness enemies are **attracted** when Auren's Light is below configurable threshold (e.g., <40)
- [ ] Proximity to Auren drains his Light passively (configurable rate per archetype)
- [ ] Attacks drain Light directly (not a standard damage value)
- [ ] Enemy health component with configurable values
- [ ] Enemies must not clip through world geometry (NavMesh required in all traversable areas)
- [ ] Hit reactions on damage received
- [ ] Death/dissolution animation when HP reaches 0

### 4.2 Lurker

- [ ] Stalks Auren at the edge of his light radius — maintains configurable standoff distance
- [ ] Does not attack while Auren's Light is above threshold; attacks when Light drops
- [ ] Attack: lunge from standoff distance with telegraphed animation
- [ ] Fast movement, low health
- [ ] Destroyed on HP 0 (no purification path)
- [ ] Spawn in groups; patrol state when Auren is not detected

### 4.3 Corrupt

- [ ] Slower, heavier enemy — a former Angel consumed by Soren before he could pass through death
- [ ] Still carries a remnant of his original light — enough for the Beam to reach
- [ ] Engages Auren regardless of Light level (not repelled)
- [ ] Two defeat paths:
  - **Destroy:** Pulse/melee to HP 0 — standard dissolution. No Repentance benefit. Fast.
  - **Purify:** Beam sustained to HP 0 — purification sequence fires. Repentance state improves. May emit a small Light restore pulse.
- [ ] Purification sequence: a flash of the Corrupt's former self appears before he dissolves — no words, just recognition. Distinct VFX (enemy brightens, dissolves into light), distinct audio, brief cinematic moment
- [ ] Visually distinct from Lurker — heavier silhouette, corrupted but still recognizably Angelic in form

---

## 5. Core System Requirements

### 5.1 Death System (`UDeathSystemComponent`, C++)

- [ ] Fires when Auren's Light reaches 0
- [ ] Death sequence: distinct cinematic moment (not a black screen flash) — camera pulls back, light fades, audio motif plays
- [ ] Each death records which region and cause (proximity drain, attack, etc.)
- [ ] At least one authored world-state change fires per death (a path opens, an Echo spawns, lore fragment surfaces)
- [ ] Death count tracked; threshold-based additional revelations (e.g., 3rd death in a region unlocks hidden lore)
- [ ] Respawn: resurrection point in current region; Light restored to Grace amount

### 5.2 Grace System (`UGraceSystemComponent`, C++)

- [ ] At least one Grace event per world region
- [ ] Grace events are not triggered by player skill — they fire on authored conditions (time in region, death count, proximity to a location)
- [ ] Grace events restore Auren's Light or unlock a path without him earning it
- [ ] Non-repeatable within a single playthrough
- [ ] Visually and aurally distinct: volumetric light, distinct audio motif
- [ ] Grace events may directly interrupt a blocking system (locked door opens, enemy stands down)

### 5.3 Repentance System (`URepentanceComponent`, C++)

- [ ] Tracks player behavior on a continuous axis: Corrupt ↔ Restored (float, configurable range)
- [ ] Repentance increases when: Corrupt enemy purified, shrine interaction, non-violent resolution chosen
- [ ] Repentance decreases when: Corrupt enemy destroyed (not purified), excessive Pulse use in non-combat areas
- [ ] World regions expose material parameters driven by Repentance state (Lumen intensity, fog density, texture blends)
- [ ] Three visible world reaction states per region: Hostile (low), Neutral (mid), Restored (high)
- [ ] Repentance state does not grant power — it is expressive and narrative
- [ ] Persists across deaths within the same playthrough
- [ ] Drives ending variation: two distinct endings based on Repentance at entry to The Breaking Dawn

### 5.4 Echo System (`UEchoSubsystem`, C++)

- [ ] Records Auren's positional and action data per region during play (ring buffer, configurable duration)
- [ ] On death or region re-entry: spawns an Echo actor replaying recorded behavior
- [ ] Echo replays: movement path, combat actions, decisions made
- [ ] Echo interactions:
  - May block a path Auren previously took (forcing a new route)
  - May assist Auren if he performed a purification nearby in a prior run
  - May demonstrate consequences of prior choices
- [ ] Echo shader: translucent, desaturated, distinct from enemies and NPCs
- [ ] Auren cannot permanently destroy an Echo — only redirect or avoid
- [ ] Echo data stored per-region, survives respawn within session

---

## 6. World Region Requirements

### 6.1 Ashen Rise
- [ ] Opening region; Auren wakes here with no memory of why he was resurrected
- [ ] Environment: ash, ruin, dim light — the world mid-collapse
- [ ] Soren appears at a distance once, watches, says nothing, leaves
- [ ] Lurker enemies only
- [ ] Echo memories begin here: fragments of Auren's pre-death past surface through Echo replays
- [ ] One Grace event (a path opens with no trigger)
- [ ] NavMesh, collision, traversal complete

### 6.2 Veilwood
- [ ] Mid-game; dense, obscured — false paths, Echoes prominent
- [ ] Introduces Corrupt enemies and purification mechanic; Corrupts here still show faint Angelic features
- [ ] Soren intervenes directly for the first time — tries to stop a purification
- [ ] Echo System most active here; some Echoes replay pre-game fragments (Auren and Soren together)
- [ ] One Grace event
- [ ] NavMesh, collision, traversal complete

### 6.3 Cathedral of Silence
- [ ] Late-game; grand scale, austere — the architecture holds the record of the fall
- [ ] Soren reveals the truth here: Auren didn't die heroically — he failed to stop Soren and was consumed. The resurrection was unearned.
- [ ] Repentance System most visibly active — world state shifts with player behavior
- [ ] Both enemy archetypes present
- [ ] One Grace event
- [ ] NavMesh, collision, traversal complete

### 6.4 The Breaking Dawn
- [ ] Final region; environment brightens progressively based on Repentance state
- [ ] Soren and Auren face each other — Auren cannot win by force
- [ ] Final Grace event fires: dawn breaks from the horizon, unearned by either character
- [ ] **High Repentance ending:** Soren hesitates, the dawn touches him, he dissolves — passing through at last. World brightens slowly. Auren stands still in the first real light.
- [ ] **Low Repentance ending:** Soren rejects the dawn, is destroyed (not transformed). World is lighter but cold and incomplete. Auren survives but the restoration is partial.
- [ ] Both endings close on the same image: Auren standing alone in the dawn, no triumph, just stillness
- [ ] No enemies in final section after Grace event
- [ ] NavMesh, collision, traversal complete

---

## 7. Camera

- [ ] Third-person camera with soft lag and configurable offset
- [ ] Camera collision detection (no geometry clipping)
- [ ] During death, Grace, and purification sequences: cinematic camera takes control

---

## 8. Narrative Requirements

### 8.1 Characters
- **Auren** — player character, Angel of Light. Silent protagonist. His story is told through Echo memories and what Soren says to him.
- **Soren (The Hollow)** — primary antagonist. Former Angel, once Auren's companion. Consumed Auren's light as his first act of becoming The Hollow. Appears in each region with 1–2 authored lines. Speaks personally, not as a villain — as someone who knew Auren. Leaves rather than fighting until The Breaking Dawn.

### 8.2 Story Delivery — Three Layers (No cutscenes, no text logs, no collectible notes)

- [ ] **Soren's dialogue** — authored lines per region (1–2). Personal tone, not expository. He delivers truth without explaining it. Example register: *"You weren't sent back. You know that."*
- [ ] **Echo memories** — authored beats triggered by specific locations or death count thresholds. Echoes replay fragments from before the game's opening — Auren's past, Auren and Soren together. The player assembles what happened from Auren's own ghost.
- [ ] **The world** — the Cathedral of Silence holds the clearest record of the fall through architecture and absence. Purification restoring the world is itself narrative: the more Corrupts freed, the more the world remembers.

### 8.3 Rules
- [ ] Auren never speaks
- [ ] Soren appears in each region exactly once before The Breaking Dawn
- [ ] Purification sequences show a flash of the Corrupt's former Angelic self — no words
- [ ] No text logs, collectible notes, or UI-based lore delivery
- [ ] Ending varies based on Repentance state at entry to The Breaking Dawn

---

## 9. UI Requirements

### 9.1 HUD (In-game)
- [ ] Light level indicator — ambient, not a numeric bar (e.g., vignette darkness at edges, halo glow around Auren)
- [ ] No ammo counter, no kill counter, no score
- [ ] Subtle Repentance state cue (ambient — not a meter or label)
- [ ] Grace event: distinct non-gamified treatment (no points, no achievement pop)
- [ ] Purification prompt: brief UI cue when Beam is held on a Corrupt enemy near 0 HP

### 9.2 Menus
- [ ] Main menu: Begin, Continue, Settings, Quit
- [ ] Pause menu: Resume, Settings, Quit to Main Menu
- [ ] Death screen: reflection-toned, not game-over styled — continue option prominent

### 9.3 Settings
- [ ] Graphics quality presets
- [ ] Mouse sensitivity slider
- [ ] Audio volume sliders (Master, SFX, Music, Ambience)
- [ ] Subtitles toggle

---

## 10. Audio Requirements

- [ ] Footstep sounds per surface type
- [ ] Death sequence: solemn motif (not a sting)
- [ ] Grace event: restrained, luminous audio motif
- [ ] Purification sequence: distinct ascending audio
- [ ] Echo ambience: low unsettling presence sound
- [ ] Per-region ambient soundscape
- [ ] Adaptive music: layers respond to Light level (tension when low, resolution when high)
- [ ] Menu: minimal, understated music

---

## 11. VFX Requirements

- [ ] Pulse: radial light burst from Auren
- [ ] Beam: focused ray with intensity tied to Light level
- [ ] Purification: enemy brightens then dissolves into light particles
- [ ] Lurker dissolution: enemy collapses into dark particles on death
- [ ] Grace event: volumetric light / material pulse
- [ ] Echo: translucent desaturated material; presence glow
- [ ] Death sequence: light fading from Auren outward
- [ ] The Breaking Dawn: progressive environment brightening tied to Repentance

---

## 12. Input Requirements

### 12.1 Keyboard & Mouse (Primary)
| Action | Default Binding |
|---|---|
| Move | WASD |
| Look | Mouse |
| Jump | Space |
| Sprint | Shift |
| Pulse | Left Mouse Button |
| Beam | Right Mouse Button (hold) |
| Interact / Repent | E |
| Pause | Escape |

### 12.2 Gamepad (Secondary)
- [ ] Full gamepad support via Enhanced Input System
- [ ] Analog stick dead zone configurable

---

## 13. C++ Architecture Notes

The following systems are implemented in C++ for performance. Blueprints are used for content (levels, VFX, animations, UI):

| Class | Responsibility |
|---|---|
| `AAngelCharacter` | Auren; owns Light, Pulse, Beam |
| `ULightComponent` | Light level tracking, drain, threshold events |
| `UPulseAbility` | Radial push-back logic, cooldown |
| `UBeamAbility` | Sustained beam, Light drain, purification trigger |
| `ADarknessEnemy` | Base enemy class; Light-reactive behavior |
| `ALurker` | Standoff AI, lunge attack |
| `ACorrupt` | Dual defeat-path AI, purification flow |
| `UDeathSystemComponent` | Death sequence, world-state change dispatch |
| `UGraceSystemComponent` | Grace event tracking and firing |
| `URepentanceComponent` | Behavior tracking, state broadcast |
| `UEchoSubsystem` | Input/position recording and Echo actor spawning |
| `AEchoActor` | Echo replay; translucent, non-destroyable |

---

## 14. Technical Requirements

### 14.1 Performance Targets
- [ ] 60 FPS at 1080p on a mid-range PC (RTX 3060 equivalent)
- [ ] 30 FPS minimum at 1440p on the same hardware
- [ ] Memory budget: under 8 GB RAM during gameplay

### 14.2 Graphics
- [ ] Lumen global illumination — essential for Light-level-driven world response
- [ ] Nanite for high-poly static meshes
- [ ] Virtual Shadow Maps enabled
- [ ] Substrate material system for all new materials
- [ ] Material Parameter Collections used to drive world-state visual response from C++

### 14.3 Stability
- [ ] No crashes during a 30-minute continuous play session
- [ ] No memory leaks over a 60-minute session

### 14.4 Build & Packaging
- [ ] Packages successfully for Windows (Development and Shipping)
- [ ] Build size target: under 5 GB
- [ ] No compile errors in C++ or Blueprint graphs

---

## 15. Out of Scope (v1)

- Online or split-screen multiplayer
- Ranged weapons (firearms)
- Character customization
- Achievement / progression system
- Console ports
- Procedurally generated content
- Full cutscenes (death/grace/purification are in-engine sequences)

---

## 16. Acceptance Criteria

The game is feature-complete for v1 when:

1. Player can launch from the main menu and enter Ashen Rise with Auren's Light System active.
2. Light level drains passively and responds correctly to enemy proximity and attacks.
3. Pulse pushes back enemies; Beam can purify a Corrupt enemy with distinct sequence.
4. Lurker and Corrupt enemies behave correctly relative to Auren's Light level.
5. Auren's death (Light = 0) triggers Death System sequence and fires a world-state change.
6. At least one Grace event per region fires without Auren triggering it.
7. Repentance state tracks purification vs. destruction and produces visible world reactions.
8. Echo System spawns a replay of Auren's prior behavior that interacts with the current run.
9. All four world regions traversable with correct NavMesh, lighting, and collision.
10. Two distinct endings resolve based on Repentance state at The Breaking Dawn.
11. 60 FPS on reference hardware without crashes.
