# Dawn Beyond Death — The Story on the Road (design review and redesign)

**Status:** Review and plan 2026-12-19; built the same day (§6 has what was checked and how).
**Why:** the user asked to *"check the Design to ensure that it meets the objectives and that the storyline is cohesive and
playable. If it doesn't, redesign the maps and objectives."* Companion to [GDD.md](GDD.md), [STORY.md](STORY.md),
[WORLDS.md](WORLDS.md), [SOREN.md](SOREN.md), [AMBUSHES.md](AMBUSHES.md).

---

## 0. How it was checked

Three things were compared: what the design documents say the player should experience, what the region definitions in
code actually place (`FDBDRegionDef`: routes, beats, memories, Corrupts, objectives), and what the last full walker runs
logged (2026-11-28, `playthrough=careful`, real keys, Ashen Rise to the ending). Every authored story element was measured
against each region's **Route**, the road that the objective waymarker, the gold lamps and the test walker all follow:
how far along it, and how far off it.

The design's own rules were the yardstick:
- *"Every region teaches the player one thing about who Soren was"* and *"every beat is on the path or just off it"* (SOREN.md §0).
- *"Story beats that matter are not skippable"*, *"the player always knows where to go"* (WORLDS.md §0.4; the user, 2026-10-03).
- Pillar 4: the ending responds to the choices the player made, which needs the choice to be **visible** (GDD §3, §10).

## 1. What was wrong

### 1.1 The guided road skipped Soren's past
The four warm memories of Soren — the ones the finale's memories and both endings lean on — were all far off the road:

| Memory (SOREN.md) | Where it was | Off the road |
|---|---|---|
| B · Laughing | Ember Quarter plaza, Ashen Rise (−1100, 400) | **1.12 km** |
| A · The Oath | Drowned Chapel, Veilwood (−900, −200) | **840 m** |
| C · Teaching | Standing Stones, Veilwood (−1000, 700) | **958 m** |
| F · The Sickness | Library of Names, Cathedral (−700, −550) | **550 m**, and after the revelation along the road |

None of the last seven full walker runs logged a single memory. A player who follows the objectives meets Soren as a
figure on a ridge, one line in a grove and a confession at an altar, and then is asked to weigh what he owes him.

### 1.2 The Cathedral's record of the fall was out of place, and its payoff could not play
- The three Echoes (the Vigil, the Refusal, the Fall) stood in a row on the open approach, 200 m apart, not at the
  Chapter House and the Passing Door the story names. The Chapter House was 550 m north of the road, the Passing Door
  266 m south and 62 m down, so the door that the finale's last memory returns to was never seen.
- **The Fall never fired on the road.** Its 12 m trigger stood on the altar steps; the road goes round the altar 28 m
  away. *"This is how Auren died. The player now knows"* (STORY Scene 13) did not happen.
- The Vigil Echo had its start and end on the same spot, so both ghosts stood inside each other.
- A standing (hostile) Corrupt waited on the altar where the Fall and the revelation play.
- Soren's regret (`Cath.Soren.07`) was heard before the revelation, in a building that is *"silent on purpose"*,
  and pre-empted the moment he first speaks.
- The Ossuary ramp fell 30 m in 27 m (48°): the crypt and its shrine could not be walked into.

### 1.3 Veilwood's first Corrupt, first words and Fork did not line up
- A hostile Corrupt (the Sentry) stood on the road 500 m before the Kneeling Grove, and a kneeling one (the Sleeper)
  beside the second shrine: the "first purification choice" with Soren watching was not the first.
- Soren's lines could come before his first words: `Veil.Soren.02` played at the first purification anywhere, and the
  marsh and gate lines had no gate.
- The objective said *"Something kneels where the road divides"*. The road never divided; the route turned 75 m into the
  trees to a kneeling Corrupt, and no Lurkers were there for it to step in front of.
- The Guardian Corrupt stood on the road inside the third ambush's ring.

### 1.4 The game's central choice was invisible
Only the Controls screen said that a Beam held on a Corrupt to the end purifies it. In play the Beam's notice showed its
name and keys. A player who never opened Controls could reach the ending decided by purified-versus-destroyed without
knowing there was a choice.

### 1.5 The mercy count could be farmed
Placed Corrupts were spawned again every time their chunk streamed back in, so one Corrupt could be purified (or
destroyed) again and again by walking away and back. The count decides the ending and the +5 % ability power.

### 1.6 The documents disagreed with each other and with the game
STORY.md still describes an Echo of Auren in Ashen Rise, an unwinnable fight and Repentance endings; WORLDS.md §4 too;
GDD §12.2 says *"no quest markers"* while the game has the objective panel and waymarker the user asked for.

## 2. The redesign, in one rule

> **The road carries the story.** Every beat the ending depends on is on the road, in story order, and named by an
> objective. Optional places stay optional, off the road, for the player who wanders.

Optional objectives that the player may walk past (a memory) let go on their own once Auren is past them along the road
(`FDBDObjectiveSpawn::PassBy`), so a missed memory never points the waymarker backwards.

## 3. Region by region

Distances are metres along the road from the region's start.

### 3.1 Ashen Rise — *"he was here before you"*

**Map change: the Ember Quarter moves onto the Processional Way** (centre (−15, 430), was (−1100, 400)). The road becomes
the district's main street; the fountain plaza opens on its west side; its shrine (S5) stands at the plaza. The district
follows the slope of the road instead of a flat disc, and keeps its houses 28 m clear of the road. Its old ground fills
with the burning city like the rest; its Lurker nests stay there as roaming packs in the ruins.

| Along | Place | Beat |
|---|---|---|
| 0 | Resurrection Crater | wake in a shrine's glow; the cold lantern; two sets of footprints; the paired wings |
| 280, 730 | Ash Steps, before the Colonnade | ambushes 1, 2 |
| 925 | Colonnade north wall | the sealed passage opens (first death, or on approach) |
| 1240 | Aqueduct floor | ambush 3 |
| 1720 | Cinder Fields' edge | ambush 4 |
| **≈1820** | **Ember Quarter, the fountain plaza** | **B · Laughing** (Soren laughs; the street full of lit windows) |
| 1950 | under Soren's Ridge | Soren watches, silent — the warm memory, then the cold man, a minute apart |
| 2640 | Debris Arch | Grace: the Beam |
| 2830, 2960 | below the Gate, the Gate | ambush 5 (the Beam, just given); on to Veilwood |

Objectives: *Leave the crater* → **Go on into the burning city** (*"The road runs north through the Ember Quarter."*, lets
go 40 m past the plaza) → *Climb to the Debris Arch* → *Pass the Gate of Ash*.

### 3.2 Veilwood — *"he lit these"*

**Map changes:** the Oath and Teaching play at Lantern Clearings on the road (the Lantern Road *is* the vigil-lantern's
road, SOREN.md §3.2); the Sleeper and the Sentry move north of the Kneeling Grove; the Guardian moves under the Canopy
Walk, off the road; **the road forks** at y = 960, beside the fifth Lantern Clearing — a false road branches north-west
into the dark, its lamps long gone out, with a pack of Lurkers on it. (First built with lamps burning the forest's cold
green: on screen they blew out to the same white as the true road's, and the fork showed two lit roads.)

| Along | Place | Beat |
|---|---|---|
| 0–200 | Threshold Thicket | shrine, the paired wings; ambush 1 |
| **≈400** | **first Lantern Clearing** | **A · The Oath** — the first lantern lit hand to hand |
| 660 | among the lamps | ambush 2 (first Spitter) |
| **≈1430** | **Lantern Clearing below the Titan** | **C · Teaching** — Soren steadies Auren's Beam |
| 1730 | **Kneeling Grove** | Soren steps out of the dark: his first words. The first Corrupt — the choice |
| 1850 | north of the grove | *"I held one like that once."* |
| 1935 | Lantern Clearing | the Sleeper, lying at the lantern: a second, quiet choice |
| 2130 | under the Canopy Walk | ambush 3 (a Corrupt rises) |
| ≈2290 | on the road | the Sentry stands and turns to follow: the first Corrupt that fights |
| **≈2450** | **the Fork** | a Corrupt kneels between the true road and the false; it rises and steps into the false road, before the Lurkers coming down it. Grace: **Light Step**. The trigger (30 m) takes in the clearing's shrine too: at 18 m on the road alone, a walk that went to the shrine first passed 20 m from it and the Grace never came |
| 2730, 2985 | past the Fork, the Root Cathedral's nave | ambushes 4, 5; the gate |

Objectives: *Follow the Lantern Road* → **Reach the kneeling angel** (*"Hold the Beam on him to free him, or end him."*,
done when he is freed or destroyed, lets go 120 m on) → *Find the fork in the road* (*"Where the road divides,
something kneels between the ways."*, lets go 150 m on: a missed Grace never points the marker back; the Cathedral gives
Light Step on arrival if it was missed) → *Reach the Root Cathedral*.

Soren's later lines (`Veil.Soren.02/04/06/07/08`) wait until he has spoken at the grove.

### 3.3 Cathedral of Silence — *"what it cost"*

**Map changes: the processional way becomes the record of the fall, room by room.** The Chapter House moves onto the way
(560, 0), turned so it has a door east and west and the road runs through it. The Passing Door rises to the surface beside
the way (400, −22): a great door of light standing alone, opening onto nothing (the crypt's lower vault keeps its vault,
not a second door). The Fall's trigger moves onto the road beside the altar; the Corrupt on the altar kneels at its foot.

| Along | Place | Beat |
|---|---|---|
| 0–160 | east stair, Plaza of the Kneeling | the paired wings, shrine; ambush 1 |
| **≈260** | **the plaza's west steps** | **F · The Sickness** — the dark at his wrist, hidden in his sleeve |
| 410 | the way | ambush 2 |
| **≈555** | **Chapter House** | **G · The Vigil** — Auren keeps watch as Soren's death comes |
| **≈730** | **the Passing Door** | **H · The Refusal** — Soren steps back from the door |
| **≈900** | **the altar, south aisle** | **I · The Fall** — then Soren, already there: **the revelation** (the west doors open) |
| ≈1380 | the two plinths | Soren's regret: *"You kept watch. I remember. I wish I had been worth it."* |
| 1440, 1620 | the choir | ambush 3; the frozen forms wake — Grace: **Sanctum** |
| 2000, 2300 | the west doors | ambush 4 (Sanctum, just given); the gate |

Objectives: **Go up the processional way** (*"West from the plaza, to the Chapter House."*) → **Find the Passing Door**
(*"A door that opens onto nothing, beside the way."*) → *Go up to the altar* (*"At the east end of the nave, under the
open vault."*) → *Go out by the west doors*. The first two let go 40 m past their place. The shut doors now say *"at the
east end of the nave"* (they said *"the heart"*, and the altar is not there).

The Ossuary ramp is lengthened to 110 m (16°), so the crypt and its shrine can be walked into.

### 3.4 The Breaking Dawn
Unchanged: the road, one last ambush, the Last Road of lit lanterns and paired wings, Soren at the terrace.

## 4. Systems

| Change | Where |
|---|---|
| Placed Corrupts are remembered: purifying or destroying one records `Corrupt.<Region>.<Scene>` (saved); it is not spawned again | `ACorruptCharacter::StoryId`, `ADBDRegionActor` |
| The Beam's notice says what it does: *"Hold. Held on a Corrupt to the end, it purifies"* (every ability's notice gets its line from the Controls table) | `DBDControls::WhatFor`, `ADBDHUD::HandleAbilityUnlocked` |
| Objectives may let go once Auren is past them along the road (`PassBy`) | `FDBDObjectiveSpawn`, `DBDObjectives::Evaluate` |
| Soren's scenes and lines wait on the beats they follow (`RequiresBeat` on the lines; `Veil.Soren.02` after the grove) | region files, `ACorruptCharacter` |
| Every story beat is logged (`DBDStory: beat <id>`), so a walk shows the story it played | `UDBDGameInstance::RegisterStoryBeatFired` |

## 5. What stays off the road (for the player who wanders)
Ashen Rise: the Echo Alcove, the Watchtower, the Undercroft, the Fallen Colossus, Soren's Ridge (his worn post), the
Hollow Grove. Veilwood: the Drowned Chapel (the Bell-ringer, the Mirror), the Lantern Titan's summit, the Standing Stones,
the Weeping Pair, the Spore Marsh (*"I used to stand where the light was"*), the Withered Orchard, the false road. The
Cathedral: the cloisters, the Weighing Hall, the Bell Tower, the Library of Names (the Scribe), the Refectory, the Ossuary.
Each has shrines, Corrupts or a line; the Drowned Chapel and the Standing Stones gave up their memories to the road.
Open: a small optional memory for them (SOREN.md's "back to back" at the Standing Stones).

## 6. Checked
Every walk below was the test walker on real keys, hidden (`walk=careful` per region, `playthrough=careful` from the main
menu); the logs now carry one `DBDStory: beat` line per beat and one `DBDObjective:` line per objective given.

**Region walks, 2026-12-20 (each run went on through the gates: Ashen Rise once, Veilwood three times, the Cathedral three times):**
- *Ashen Rise:* Woke → passage → **Laughing** (staged on the road at (19, 407)) → Soren watches → the Arch (Beam) → the
  gate. Objectives in order: *Leave the crater → Go on into the burning city → Climb to the Debris Arch → Pass the Gate
  of Ash.* Blocked 0, deaths 0, fighting 20 % of play.
- *Veilwood:* **the Oath** (first clearing) → **Teaching** (below the Titan) → Soren's first words at the grove → *Reach
  the kneeling angel*, let go 120 m on → the Sleeper (freed by the walker's Beam) → **the Fork** (Light Step) → the gate.
  Blocked 0; fighting 24–27 %; two falls at the last ambush in every run, before and after this change (the ambush's
  own mercy then takes its last wave, AMBUSHES.md).
- *The Cathedral:* **Sickness** → **Vigil** → **Refusal** → **Fall** → **the revelation** → Sanctum → the gate, the same
  order in all three runs, with the objectives *Go up the processional way → Find the Passing Door → Go up to the altar
  → Go out by the west doors.* Blocked 0; fighting 32–33 %.
- Found and fixed on the way: the Fork's first trigger (18 m on the road) missed a walk that went to the fifth
  clearing's shrine first, and the Grace never came (now 30 m, taking in the clearing; the objective lets go 150 m on);
  the false road's cold-lit lamps read as lit road on screen (now gone out).

**The whole game from the main menu** (`4:newgame;8:playthrough=careful`, after the last change): every beat above in
the same order, region after region, with Light Step from the Fork and Sanctum from the Cathedral; blocked 0 everywhere;
fighting 20 % / 27 % / 31 % / 4 % of play by region; no crash. It reached Soren's fight at 46 minutes and took him to 41
of 2700 in phase 3, then fell there five times running; the run was stopped there. Those falls were the test bot, which
aimed the Beam at a dark pillar's foot and never relit one (FINALE.md, 2026-12-21). With the bot fixed, the same run
from the menu went all the way (2026-12-21): Ashen Rise, Veilwood, the Cathedral and the Breaking Dawn with blocked 0,
Soren beaten 52 minutes in (phase 3 in 69 s, no fall in the fight), then the ending and back to the main menu, no crash.
The ending was Elimination, 2 purified and 2 destroyed: the walker Beams the Corrupts set on the road (the Sleeper,
ChoirPraying) and Pulses down the ones that rise at the end of an ambush ring (Veil3, Cath2) - its choice, not the
game's.

**Seen from eye height (`Saved/Screenshots/DBD_*`):** the Processional Way open through the Ember Quarter
(`ash_ember_south`, `ash_plaza`); the fork from the road and from above, the lit road going on and the dark one leaving
it (`fork2_eye`, `fork2_eye_left`, `fork2_above`); the Grace's cut and the Light Step notice with its line
(`veil_fork_t21`); the Beam notice, *"Hold. Held on a Corrupt to the end, it purifies"* (`veil_fork_t16`); the Chapter
House on the way with the altar's light through its door (`cath_chapter_east`), the Vigil inside it
(`cath_chapter_inside`), the Passing Door beside the way (`cath_passing_door`), the nave's east end (`cath_altar_approach`).

**Not checked:** Play-in-Editor (the HUD change is one more line in the ability notice's existing text block); how the
memories feel to a person (they were staged and played; the walker cannot judge them).
