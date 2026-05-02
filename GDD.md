# Dawn Beyond Death — Game Design Document

**Version:** 1.0  
**Date:** 2026-04-30  
**Engine:** Unreal Engine 5  
**Architecture:** C++ core systems; Blueprint for content (levels, VFX, UI, animations)  
**Platform:** Windows (primary)  
**Status:** Pre-production

---

## Table of Contents

1. [High Concept](#1-high-concept)
2. [Core Themes](#2-core-themes)
3. [Design Pillars](#3-design-pillars)
4. [Story](#4-story)
5. [Characters](#5-characters)
6. [World](#6-world)
7. [Core Systems](#7-core-systems)
8. [Player Design](#8-player-design)
9. [Enemy Design](#9-enemy-design)
10. [Progression & Endings](#10-progression--endings)
11. [Camera](#11-camera)
12. [UI & HUD](#12-ui--hud)
13. [Audio](#13-audio)
14. [VFX](#14-vfx)
15. [Input](#15-input)
16. [Technical](#16-technical)

---

## 1. High Concept

You are an Angel of Light who wakes up dead — and inexplicably alive again. The world has been consumed by darkness. The being who caused it was once your companion. You cannot overpower him. You cannot outrun the truth of what happened. The only path forward is through.

**Player goal:** Not mastery. Transformation.

---

## 2. Core Themes

The game is grounded in the themes of death and resurrection — specifically the idea that death is not the end, that what follows cannot be earned, and that transformation is only possible after surrender.

These themes are expressed through mechanics, not dialogue. The game never preaches. It shows.

| Theme | How it appears in the game |
|---|---|
| **Death is not the end** | Auren resurrects after every death. Each death changes the world. |
| **Grace cannot be earned** | Grace events fire without player input. Light is restored without the player deserving it. |
| **Transformation requires surrender** | The final fight cannot be won by force. Soren can only pass through if he stops resisting. |
| **The world reflects the soul** | Environment, enemy behavior, and endings all respond to how the player played. |

---

## 3. Design Pillars

Four pillars govern every design decision. Any feature that does not serve at least one pillar should be cut.

### Pillar 1 — Death Reveals Truth
Every time Auren dies, something in the world changes and something hidden surfaces. Death is not punishment. It is revelation. The player should not fear death — they should understand it as part of the journey.

### Pillar 2 — Grace Interrupts Systems
At least once per region, something helps Auren that he did not earn. A path opens. A Corrupt steps aside. The dawn breaks. These moments must be authored, distinct, and non-gamified. No points. No achievement pop. Just the thing that happens.

### Pillar 3 — You Cannot Perfect Yourself
Light drains passively. The fight against Soren cannot be won. There is no flawless path. This is structural, not punitive — the game is designed so that self-reliance always falls short.

### Pillar 4 — The World Reflects the Soul
The environment, the enemies, and the ending all respond to what the player chose throughout the game. This is not a morality system with rewards. It is the world being honest about what happened.

---

## 4. Story

### Background

Auren and Soren were Angels of Light — companions. When death came for Soren, he refused it. Rather than pass through, he consumed darkness to survive and persist. He became The Hollow.

Auren tried to stop him. He failed. Soren consumed Auren's light as the first act of becoming The Hollow. Auren died.

The game begins with Auren's resurrection. It is unexplained and unearned. Something sent him back. Neither Auren nor Soren knows what or why — and the game never names it.

### The World

The world has been consumed by Soren's darkness since Auren's death. The beings that once inhabited it — other Angels — were consumed by Soren. The fully consumed became Lurkers, formless and driven only by proximity to light. Those who still carried a remnant of themselves became Corrupts — trapped inside the darkness with enough of their former nature intact to be reached, if Auren chooses to try.

### The Arc

Auren moves through four regions toward a confrontation he cannot win. Along the way he frees Corrupts, watches his own past surface through Echo memories, and hears Soren speak to him — not as a villain, but as someone who knew him.

In the Cathedral of Silence, Auren learns the full truth of what happened through his own Echo memories: he did not die heroically. He failed and was consumed.

In The Breaking Dawn, Auren faces Soren. He cannot defeat him. Then the dawn comes — unearned, from outside either of them — and offers Soren the same passage he has refused since before the game began.

What Soren does with that offer depends on who Auren has been.

### Story Delivery

The story is told through three layers. There are no cutscene videos, no text logs, no collectible notes.

- **Soren's dialogue** — 1 to 2 authored lines per region. Personal, not expository. He speaks to Auren as someone who knew him.
- **Echo memories** — fragments of Auren's past replay through his own ghost. The player assembles the history of the fall from what they see.
- **The world itself** — the Cathedral's architecture holds the record of what happened. The world's state reflects what Auren has done.

---

## 5. Characters

### Auren — Angel of Light

The player character. Silent. His story is told through Echo memories and what Soren says to him.

At the start of the game he is disoriented, diminished, and without context. He does not know why he was resurrected. He does not know what he is supposed to do. He moves forward because there is nowhere else to go.

His arc is not a power fantasy. He does not grow stronger. He grows toward understanding.

**Visual identity:** Winged Angelic form. His wings and armor are present but worn — the light in him is real but reduced. His light is his most defining feature: it illuminates the world around him and determines how enemies behave.

### Soren — The Hollow

The antagonist. Former Angel, once Auren's companion.

Soren refused death. He consumed darkness to survive and became The Hollow — the ruling force of the world's corruption. He is not a monster. He is someone who made a specific choice and has spent an unknown amount of time building a world around that choice.

He is intelligent. He is certain — until the Cathedral, where Auren's unexplained resurrection begins to bother him in a way he cannot resolve.

His dialogue is personal, not villainous. He does not monologue. He says true things in few words and leaves. He appears once per region until the final confrontation.

**Visual identity:** Angelic silhouette consumed by darkness. The shape of what he was is still there — broad, winged, upright — but the light is gone and the darkness has taken its place. He is recognizable as an Angel who chose otherwise.

**Soren's arc:** Certain → Unsettled (Cathedral) → Resolved to resist (Breaking Dawn) → [ending dependent]

### The Corrupts

Former Angels consumed by Soren before they could pass through death. They are not enemies in the traditional sense — they are victims. They still carry a remnant of their original light, which is why Auren's Beam can reach them.

Each Corrupt's silhouette is still recognizably Angelic: broad frame, the suggestion of wings no longer there, posture that was once purposeful. The darkness has distorted them but not erased them entirely.

Auren can destroy them or free them. Freeing a Corrupt shows a flash of who he was before he dissolves into light. The world is slightly more restored wherever a Corrupt is freed.

### The Lurkers

Fully consumed. Nothing of the Angel remains. They are driven entirely by proximity to Auren's light — repelled when it is strong, drawn toward him when it is weak. They are not characters. They are the consequence of what Soren does to those he consumes when nothing is left.

---

## 6. World

The game is linear: Ashen Rise → Veilwood → Cathedral of Silence → The Breaking Dawn.

Each region expresses a distinct atmosphere and advances a distinct part of the story. The world's visual state within each region responds to the Repentance system — how Auren has treated the Corrupts and the choices he has made.

### Ashen Rise

The opening region. Auren wakes here.

**Atmosphere:** Ash, ruin, collapsed structures that were once grand. The sky is dark. No sun. The world is mid-collapse, not post-collapse — something is still happening to it.

**Story function:** Disorientation. Auren does not know why he is here. The player does not know why either. The Light system, Echo system, and death mechanics are introduced here through experience, not tutorial.

**Key events:** First Soren appearance (silent, watching). First death and resurrection. First Grace event (a sealed passage opens for no reason).

**Enemy composition:** Lurkers only.

### Veilwood

The middle region. Dense, obscured, hostile.

**Atmosphere:** A forest consumed — growth that has gone wrong, tangled and lightless. False paths. The darkness is deeper here and Auren's Light drains faster. The forest does not want to be navigated.

**Story function:** The introduction of the Corrupts and the purification choice. Soren speaks for the first time. Echo memories begin showing Auren and Soren together, before the fall.

**Key events:** First Corrupt encountered (player chooses to destroy or purify). First Echo memory of Auren and Soren as companions. Soren intervenes to test Auren. Grace event — a Corrupt clears the path without being asked.

**Enemy composition:** Lurkers and Corrupts.

**World response to Repentance:** High purification — light filters through the canopy, the density eases, the darkness draws back. Low purification — the forest remains hostile and close.

### Cathedral of Silence

The late-game region. Grand, austere, record of the fall.

**Atmosphere:** Enormous interior architecture. The ceiling disappears into darkness. The walls hold frozen Angelic forms — beings consumed mid-fall, embedded in the stone. Empty pedestals. Shattered light fixtures. The Cathedral is what this world was, and what Soren did to it.

**Story function:** The full truth of Auren's death is revealed through Echo memories at authored locations inside the Cathedral. Soren speaks at length for the first time — he reveals the truth plainly and is, for the first time, unsettled by it. The Repentance system is most visibly active here.

**Key events:** Three sequential Echo memories revealing the fall. Soren's revelation scene. Grace event — the frozen forms in the walls illuminate briefly and scatter the Lurkers.

**Enemy composition:** Lurkers and Corrupts.

**World response to Repentance:** High repentance — some frozen forms have dissolved, replaced by stone that is lighter. Low repentance — all forms remain, the Cathedral feels more complete in its desolation.

### The Breaking Dawn

The final region. Between states.

**Atmosphere:** Transitional — ash and emerging light, the proportions determined by Repentance state. The world is on the edge of something. It has not arrived yet.

**Story function:** The final confrontation with Soren. The unavoidable Grace event. The ending.

**Key events:** Brief stillness before Soren. The final confrontation (unwinnable by force). The dawn breaking on the horizon. The ending — two variants based on Repentance state.

**Enemy composition:** None after the Grace event.

---

## 7. Core Systems

### 7.1 Light System

Light is Auren's health, weapon power, and spiritual state — unified into one value.

**Range:** 0–100 (float). Configurable max.

**Drain sources:**
- Passive ambient drain (rate configurable per region; darkness zones drain faster)
- Lurker proximity drain (continuous while within range)
- Corrupt proximity drain (lower rate than Lurkers)
- Direct attack from enemies (drains Light directly, not a separate health pool)
- Beam ability active (costs Light to use)

**Restore sources:**
- Grace events (authored — never earned)
- Repentance shrines (player-initiated interaction)
- Corrupt purification (small restore pulse — optional and variable)
- Respawn after death (partial restore — never full)

**Thresholds (all configurable):**
- Above 60: enemies repelled, full movement speed, Beam available
- 25–60: enemies neutral to approaching, movement normal
- Below 25: enemies attracted, movement slowed, Beam locked
- 0: Death System fires

**World response:** Lumen lighting and Material Parameter Collections respond to Auren's Light level in real time — the world brightens or darkens with him.

### 7.2 Death System

Fires when Auren's Light reaches 0.

**Sequence:**
1. Camera pulls back from Auren slowly
2. His Light fades outward from his body
3. An authored memory fragment surfaces (scripted per death / region)
4. An authored world-state change fires (a path opens, an Echo spawns, something shifts)
5. Auren respawns at the nearest resurrection point with partial Light restored

**Tracking:**
- Region of death recorded
- Cause of death recorded (proximity drain / attack)
- Death count per region tracked; threshold events unlock additional Echo memories

**Tone:** Death sequences are solemn, not punitive. The camera movement is slow. The audio is a held tone, not a sting. Auren's light leaving him is a fading, not an explosion.

### 7.3 Grace System

Grace events are authored moments where something helps Auren without him earning it.

**Rules:**
- At least one per region
- Not triggered by player skill — they fire on authored conditions (time in region, proximity to a location, death count threshold)
- Non-repeatable within a playthrough
- Visually and aurally distinct from all other events (volumetric light, a specific audio motif)
- May directly interrupt a blocking system

**Examples by region:**
- Ashen Rise: a sealed passage opens for no reason
- Veilwood: a Corrupt clears the forward path without being prompted
- Cathedral: the frozen wall forms illuminate and scatter the Lurkers
- Breaking Dawn: the dawn itself — the final and largest Grace event

**Tone:** Grace events are quiet. No UI notification. No points. No achievement pop. The player simply has something they did not have before.

### 7.4 Repentance System

Tracks Auren's behavior on a continuous float axis: Corrupt ↔ Restored.

**Increases (toward Restored):**
- Corrupt enemy purified via Beam
- Repentance shrine interaction
- Non-violent resolution of an encounter

**Decreases (toward Corrupt):**
- Corrupt enemy destroyed (not purified)
- Excessive Pulse use in non-combat areas

**World response:**
- Drives material parameters per region (fog density, ambient light, texture blends)
- Three visible states: Hostile (low value), Neutral (mid), Restored (high)
- Persists across deaths within the playthrough
- Determines ending variant at entry to The Breaking Dawn

**Design intent:** The system does not reward repentance with power. The world changes expressively, not transactionally. The player who purifies Corrupts does not get stronger — the world around them becomes more itself.

### 7.5 Echo System

Records Auren's position and action data per region and replays it as Echo actors.

**Recording:** Ring buffer of position, rotation, ability use, and decision points. Configurable duration. Per-region.

**Playback triggers:**
- On death: an Echo spawns replaying prior behavior in the region
- On region re-entry: prior run Echo available
- At authored locations: pre-game Echo memories trigger (scripted, not from current-run data)

**Echo behavior:**
- Replays movement path and actions
- May block a path Auren previously took
- May assist Auren if he performed a purification at that location in a prior run
- May demonstrate consequences of prior choices

**Visual identity:** Translucent, desaturated material. Auren's own shape, unmistakably — but not current. A presence glow. Distinct from enemies and NPCs.

**Rules:** Auren cannot permanently destroy an Echo. Only redirect or avoid. The past cannot be erased.

---

## 8. Player Design

### 8.1 Auren

**Class:** `AAngelCharacter` (C++)

Auren is a third-person character controlled via `UCharacterMovementComponent`. His movement speed scales with his Light level — full speed at high Light, slowed at low Light.

### 8.2 Movement

- Walk, jog, and run with smooth locomotion blending
- Jumping with airborne and landing animations
- Interaction system (E key): doors, shrines, Echoes, grace points
- Sprint (Shift): available at full speed threshold only

### 8.3 Abilities

Auren has two abilities. Both are implemented in C++.

#### Pulse
**Input:** Left Mouse Button  
**Class:** `UPulseAbility`

A radial burst of light emitted from Auren. Pushes back all darkness enemies within a configurable radius. Damage scales with current Light level. Costs no Light — it is a defensive tool. Short configurable cooldown.

Pulse is available at all Light levels. It is the tool of survival when the player cannot afford the Beam.

#### Beam
**Input:** Right Mouse Button (hold)  
**Class:** `UBeamAbility`

A sustained, directed beam of light. Continuously damages a targeted enemy. If held on a Corrupt until his HP reaches 0, the purification sequence fires instead of standard dissolution.

The Beam costs Light passively while active. It is locked when Auren's Light drops below a configurable threshold (default: 25). Using the Beam on a Corrupt is the morally positive and mechanically costly choice — Auren spends his own light to reach someone else's.

### 8.4 Death & Respawn

When Light reaches 0, the Death System fires. No lives. No game over screen. Auren returns to the nearest resurrection point with partial Light restored by Grace — never by anything he did.

---

## 9. Enemy Design

### 9.1 Base Class: `ADarknessEnemy`

All darkness enemies share:
- Perception via sight and Auren's Light level (brighter = detected at greater range)
- Light-reactive behavior: repelled above threshold, attracted below threshold
- Proximity Light drain on Auren
- HP component with configurable values
- Hit reactions, death/dissolution animation

### 9.2 Lurker

**Class:** `ALurker`

**Identity:** Fully consumed. Nothing of the Angel remains. Fast, low health, pack behavior.

**Behavior:**
- Maintains standoff distance at the edge of Auren's light radius
- Does not attack while Auren's Light is above threshold
- Attacks (lunge with telegraphed animation) when Light drops
- Patrols in groups when Auren is undetected

**Defeat path:** Destroyed on HP 0. No purification possible. No Repentance effect.

**Design intent:** The Lurker teaches the player to maintain their Light. It is a system-teaching enemy, not a moral one.

### 9.3 Corrupt

**Class:** `ACorrupt`

**Identity:** A former Angel consumed before he could pass through death. He still carries a remnant of his original light. He is slower and heavier than a Lurker. His silhouette is still recognizably Angelic.

**Behavior:**
- Engages Auren regardless of Light level (not repelled)
- Slower movement, heavier attacks
- Proximity drains Auren's Light at a lower rate than Lurkers

**Defeat paths:**

| Path | Method | Effect | Repentance |
|---|---|---|---|
| Destroy | Pulse or melee to HP 0 | Standard dissolution into dark particles | Decreases |
| Purify | Beam sustained to HP 0 | Purification sequence fires | Increases |

**Purification sequence:** The Corrupt's form brightens from within. A flash — his former Angelic self, visible for under 2 seconds. He dissolves into light, not darkness. The world lightens slightly at that location. A small Light restore pulse may emit (configurable).

**Design intent:** The Corrupt is the game's central moral object. Every encounter with a Corrupt is a choice about what Auren does with someone who cannot ask to be saved.

---

## 10. Progression & Endings

### 10.1 Structure

The game is linear. There are no side quests, no branching paths, no optional regions. Progression moves through four regions in sequence. The Repentance system accumulates across all of them and determines the ending.

### 10.2 Ending Variants

Two endings, determined by Repentance state at entry to The Breaking Dawn.

**High Repentance — The Passing**

The dawn breaks. Soren looks at it and at Auren. He says: *"I don't know what this is."* He does not fight the light. He dissolves into it — not destroyed, but passing through at last. The Corrupts freed throughout the playthrough dissolve in the distance. The frozen forms in the Cathedral, visible far behind, go dark and lighter and then gone. The world brightens fully. Auren stands alone in the first real light. He does not move dramatically. He stands in it.

**Low Repentance — The Destruction**

The dawn breaks. Soren raises against it — darkness pouring from him. The light consumes him violently. He is ended, not transformed. The world is lighter but incomplete. Some frozen forms remain. The sky is brighter but cold. Auren survives. The restoration is partial.

**Both endings share the same final image:** Auren standing alone in the dawn. Stillness. The difference is in the world behind him and the quality of the light.

---

## 11. Camera

**System:** Third-person camera with soft lag and configurable offset.

- Camera collision detection — no geometry clipping
- During death sequences: cinematic camera takes control (slow pull-back)
- During Grace events: cinematic camera holds on the event
- During purification sequences: brief camera push toward the Corrupt
- During Soren's appearances: cuts to authored angles, returns to player on exit
- Control returned to player at the end of all cinematic sequences

---

## 12. UI & HUD

### 12.1 Design Philosophy

The HUD is minimal by design. The game communicates through the world, not through indicators. Numerical values are not shown to the player.

### 12.2 In-Game HUD

| Element | Implementation |
|---|---|
| Light level | Vignette darkness at screen edges (increases as Light drops); halo glow around Auren (fades as Light drops) |
| Repentance state | Subtle ambient shift — no meter, no label |
| Grace event | No UI notification. The event speaks for itself. |
| Purification prompt | Brief visual cue when Beam is held on a Corrupt near 0 HP |

No ammo counter. No kill counter. No score. No quest markers.

### 12.3 Menus

**Main menu:** Begin, Continue, Settings, Quit  
**Pause menu:** Resume, Settings, Quit to Main Menu  
**Death screen:** Reflection-toned — not game-over styled. Continue is the primary option.

### 12.4 Settings

- Graphics quality presets
- Mouse sensitivity slider
- Audio volume sliders: Master, SFX, Music, Ambience
- Subtitles toggle

---

## 13. Audio

### 13.1 Music

Adaptive. Music layers respond to Auren's Light level in real time:
- High Light: resolution-toned layers present
- Low Light: tension layers increase, resolution layers drop
- Death sequence: single solemn motif — not a sting
- Grace event: a restrained, luminous harmonic tone. Brief.
- Purification: ascending audio distinct from all other events
- Ending (high Repentance): a single held tone after silence
- Ending (low Repentance): a lower, unresolved tone after silence
- Menu: minimal, understated

### 13.2 Ambient

Each region has a distinct ambient soundscape:
- Ashen Rise: wind, settling ash, silence beneath
- Veilwood: dense forest sounds distorted — something wrong in the growth
- Cathedral of Silence: extreme reverb on all sounds; the silence between them is the point
- The Breaking Dawn: the ambient shifts during the region, brightening with the world

### 13.3 Characters

- Auren: footsteps per surface type. No voice.
- Soren: voiced. Tone — measured, certain, personal. Not theatrical.
- Echoes: a low, unsettling presence tone. No voice.
- Corrupts: hit reaction sounds; purification sequence has a distinct audio event
- Lurkers: ambient stalking sound; attack audio; dissolution audio

---

## 14. VFX

| Effect | Description |
|---|---|
| Pulse | Radial light burst from Auren; intensity tied to Light level |
| Beam | Focused ray; intensity and width tied to Light level |
| Purification | Corrupt brightens from within; former self flashes; dissolves into light particles |
| Corrupt destruction | Dissolves into dark particles — no flash, no light |
| Lurker dissolution | Collapses into dark particles on death |
| Grace event | Volumetric light from above; distinct from Auren's glow (warmer, wider) |
| Echo presence | Translucent desaturated material; faint ambient glow |
| Death sequence | Light fades outward from Auren's body; world desaturates |
| Memory flash | Brief, abstract image — two tones only, not full render |
| Breaking Dawn | Progressive environment brightening tied to Repentance state |
| Soren presence | Darkness draws close around him; ambient particles |

---

## 15. Input

### 15.1 Keyboard & Mouse

| Action | Binding |
|---|---|
| Move | WASD |
| Look | Mouse |
| Jump | Space |
| Sprint | Left Shift |
| Pulse | Left Mouse Button |
| Beam (hold) | Right Mouse Button |
| Interact / Repent | E |
| Pause | Escape |

### 15.2 Gamepad

Full gamepad support via Enhanced Input System. Analog stick dead zone configurable in settings.

---

## 16. Technical

### 16.1 C++ Architecture

Core systems are implemented in C++ for performance and control. Blueprint is used for content authoring (levels, VFX, UI, animation).

| Class | Responsibility |
|---|---|
| `AAngelCharacter` | Auren — movement, input, ability ownership |
| `ULightComponent` | Light level tracking, drain, threshold events, world broadcast |
| `UPulseAbility` | Radial push-back, cooldown, Light-scaled damage |
| `UBeamAbility` | Sustained beam, Light drain, purification trigger |
| `ADarknessEnemy` | Base enemy — Light-reactive AI, proximity drain |
| `ALurker` | Standoff AI, lunge attack, pack behavior |
| `ACorrupt` | Dual defeat-path AI, purification flow, flash sequence |
| `UDeathSystemComponent` | Death sequence, memory trigger, world-state change dispatch |
| `UGraceSystemComponent` | Grace event tracking, authored condition evaluation, firing |
| `URepentanceComponent` | Behavior float tracking, state broadcast to Material Parameter Collections |
| `UEchoSubsystem` | Ring buffer recording, Echo actor spawning, authored memory playback |
| `AEchoActor` | Echo replay actor — translucent, non-destroyable, interaction logic |

### 16.2 Rendering

- Lumen global illumination — essential for real-time world response to Light level
- Nanite for high-poly static meshes
- Virtual Shadow Maps
- Substrate material system for all new materials
- Material Parameter Collections driven from C++ to express Repentance and Light state in the world

### 16.3 Performance Targets

| Target | Spec |
|---|---|
| 60 FPS | 1080p, RTX 3060 equivalent |
| 30 FPS minimum | 1440p, same hardware |
| RAM budget | Under 8 GB during gameplay |
| Build size | Under 5 GB packaged |

### 16.4 Stability

- No crashes during a 30-minute continuous session
- No memory leaks observable over a 60-minute session
- No compile errors in C++ or Blueprint graphs
- Packages successfully for Windows (Development and Shipping)

### 16.5 Out of Scope — v1

- Online or split-screen multiplayer
- Ranged weapons (firearms)
- Character customization
- Achievement or progression system
- Console ports
- Procedurally generated content
- Pre-rendered cutscenes

---

## Appendix — Companion Documents

| Document | Purpose |
|---|---|
| [REQUIREMENTS.md](REQUIREMENTS.md) | Detailed technical and feature requirements with acceptance criteria |
| [STORY.md](STORY.md) | Full scene-by-scene story breakdown with cutscene / gameplay labels |
