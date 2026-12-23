# Dawn Beyond Death — Ambushes on the road

**Status:** Built 2026-11-23 and balanced 2026-11-27 (the user: "Build as planned", then "make sure it balances travelling
and action gameplay"). §5 has what changed from the plan and the measured pace.

**Why:** the user said "there is not much action in the game, lots of walking". Measured: each region is about 3 km of road
(about 12 minutes walking, 7 sprinting). Of 33 Lurker nests in Ashen Rise, none is within 20 m of the road and one within
50 m; Veilwood has 24 nests, none within 20 m. A Lurker notices Auren from 8 m at full Light. So a player who keeps to the road,
which every lamp, beacon and the new waymarker tell them to do, can walk start to gate without a fight. The user chose
**ambushes on the road** from four options. The other three (livelier nests, less walking, set pieces and mini-bosses) stay
open for later.

## 1. What an ambush is

A place on the road where the dark rises to stop Auren, and he must drive it back before he can go on.

1. **The ring closes.** When Auren comes within about 20 m of the site, a ring of black thorns veined with violet light, about 22 m
   across, bursts up around him (the violet of Soren's wounds, so it reads as Soren's dark). He
   cannot leave the ring. A low sound and a short shake of the camera.
2. **The dark rises in waves.** Lurkers (and later Spitters) claw up one after another from all sides of the ring.
   Each new wave starts when the last is down to one enemy, so there is never a pause with nothing to do.
3. **Corrupts in some ambushes.** A Corrupt rises alone, once everything else in the ring is down. Killing it is "destroyed"; purifying it counts as mercy
   (the ending's count), so the moral choice comes up mid-fight, under pressure.
4. **The ring falls.** When the last enemy is gone the thorns sink, a breath of Light returns (+35 %), and the road goes on.
   The ambush is recorded (`Amb.<Id>` beat, saved) and never comes back.
5. **On screen:** the objective panel switches to *"Drive back the dark — 5 remain"* while the ring stands (the waymarker
   hides), then returns to the region's objective.

### It fits the four systems (GDD)
- **Death:** falling in an ambush returns him to his last shrine and resets the ambush (the ring is gone until he comes back).
- **Grace:** if he falls **twice** at the same ambush, the next time a Grace comes on it: light falls through the ring and its
  last wave never rises and those that do are no stronger than any other. A third fall and the thorns stay down: the dark
  lets him pass. Unearned help, the way the game's other Graces work, and nobody gets stuck.
- **Repentance:** high Repentance makes the Corrupts in an ambush rise kneeling (easier to purify); low, they rise fighting.
- **No ranged weapons:** nothing changes in Auren's kit. The ambushes are where Pulse, Beam, Light Step and Sanctum get used.

## 2. Where (on the road, at least 40 m from any shrine)

Difficulty climbs inside each region and across the game, and each ambush comes **after** the ability it tests is given.

| Region | Ambush | On the road | Waves (L = Lurker, S = Spitter, C = Corrupt) | What it asks |
|---|---|---|---|---|
| **Ashen Rise** (Pulse; Beam at the Debris Arch) | 1 · The Ash Steps | y −1100 | 3 L | Learn Pulse: keep them off |
| | 2 · Before the Colonnade | y −650 | 4 L → 4 L | Two waves; watch the Light |
| | 3 · The Aqueduct floor | y −150 | 4 L → 4 L | Longer waves, Light running down |
| | 4 · The Ember Quarter (was "Edge of the Cinder Fields": the Quarter moved onto the road, STORYPATH.md) | y +330 | 4 L → 4 L → 3 L | Three waves, before Soren laughs and Soren watches |
| | 5 · Below the Gate of Ash | y +1430 | 5 L → 5 L | Beam, just given |
| **Veilwood** (Light Step at the Fork; Spitters) | 1 · The Threshold roots | y −1200 | 4 L | The forest drains faster: be quick |
| | 2 · Among the lamps | y −750 | 3 L + 1 S → 4 L | First Spitter: pop bolts with Pulse |
| | 3 · North of the Grove | y +700 | 4 L + 1 S → 3 L + 1 C | Mixed range |
| | 4 · Past the Fork | y +1200 | 4 L + 1 S → 4 L | Light Step through the bolts |
| | 5 · The Root Cathedral's nave | y +1450 | 4 L + 1 S → 4 L + 1 S → 2 C | Everything so far |
| **Cathedral** (Sanctum near the Library) | 1 · The Plaza of the Kneeling | x +950 | 5 L → 4 L + 1 S | Open ground, many at once |
| | 2 · The nave, before the Echoes | x +700 | 4 L + 1 S → 4 L + 1 C | Columns for cover |
| | 3 · The choir (after the revelation) | x −300 | 4 L + 1 S → 4 L + 1 S | Soren's words still on screen: the dark answers |
| | 4 · The west doors | x −860 | 5 L + 1 S → 5 L → 3 L + 1 S + 2 C | Sanctum, just given: the hardest |
| **Breaking Dawn** | 1 · The last of the dark | first third, x ≈ −1100 | 4 L → 3 L | One last stand; then the road is quiet to Soren |

Fifteen ambushes (planned at 45–90 seconds each; measured at 10–60 s for the walker, §5) add roughly 10–15 minutes of fighting across the game and break every walk
into stretches of about 500 m. The Breaking Dawn stays mostly calm on purpose: the walk to Soren is meant to be reflective.

## 3. Built as

- `FDBDAmbushSpawn` in `FDBDRegionDef` (id, name, position on the road, ring radius, waves of L/S/C), authored in each region
  file like the shrines and objectives.
- `ADBDAmbush`: a trigger (with the `CheckInside()` fix streamed triggers need), the thorn ring (procedural mesh, rising and
  sinking, blocking collision), wave spawning with the same `BP_Lurker` / `BP_Corrupt` classes and the existing Spitter flag,
  rising from the ground in a burst of ash. Enemies spawned by an ambush always know where Auren is.
- The objective panel's ambush line (`DBDObjectives`), the Grace after two falls, the Light reward and the saved beat.
- Sounds: the existing cues, no new ones: `Soren_Wrath` + `Rumble` as the ring rises, `Impact` as each one claws up, `Corrupt_Moan` for a wave with Corrupts, `Grace` when the ring falls.
- Harness: `ambush=<id>` starts one where Auren stands; the playthrough walker fights its way through (the Soren bot's
  Pulse/Beam logic), so the full playthrough test still runs start to end.
- Tests: hidden screenshots of an ambush in each region, a walker run of each region with real keys, and a check in
  Play-in-Editor (how the user plays).

## 4. Questions the plan left open (built with these defaults; any can change)

1. The ring can't be left (the wall blocks Light Step and jumps too). Letting the player run past with enemies chasing is
   still possible.
2. Fifteen ambushes, as planned.
3. No concept art first: straight to building.

## 5. As built, and the measured pace (2026-11-27)

The user asked that it "balances travelling and action gameplay". Measured with the playthrough walker (`walk=careful`,
real keys, resting at shrines, fighting every ring), one unbroken run from the Ashen Rise to Soren:

| Region | Whole region | Travel | Fighting | Fighting, share of play | Falls (walker) |
|---|---|---|---|---|---|
| Ashen Rise | 9.7 min | 7.4 min | 2.2 min (5 rings, 10–36 s each) | 22 % | 0 |
| Veilwood | 15.7 min | 10.8 min | 4.5 min (5 rings, 9–59 s each) | 30 % | 3 |
| Cathedral | 13.5 min | 9.1 min | 3.8 min (4 rings, 17–50 s each) | 29 % | 3 |
| Breaking Dawn | — | — | 1 ring, 20 s | — | 0 |

The walk is now broken every 2–3 minutes by a fight, and fighting takes about a quarter to a third of the play. The walker
never dodges, so a person should fall less and fight a little longer. Before the ambushes it was close to 0 %.

### What changed from the plan, and why (each from a measured run)
- **Ashen Rise is Lurkers only.** The world keeps Corrupts out of the Ashen Rise, and before the Debris Arch there is no
  Beam to purify one.
- **They rise one at a time** (0.6 s apart), not as a whole wave at once, and **risen Lurkers take 1.6× the usual** to
  put down (Spitters 1×). With whole waves and normal health, eight Lurkers fell in 14 s.
- **Light back when a ring falls: 35 %** (the plan said 15 %). At 15 % and 25 % the walker went into the next ring with
  20–40 % Light and fell there.
- **At least 50 % Light coming into a ring.** It rises, and a breath of Light meets it. Walking in at 32 % was a fall
  every time.
- **Spitters in a ring keep 4.5–8.5 m off and throw every 4 s** (in the open: 8–13 m, every 3.2 s). The ring is 11 m
  from its middle, so a Spitter backed into the thorns out of reach. The waves have one Spitter at most, where the plan had
  two.
- **A Corrupt rises alone, kneeling, once the rest are down.** Rising with the last wave, at the end of the fight and with
  Light low, it was the cause of most falls, and the choice to purify or destroy was lost in the fight. Repentance no longer
  decides whether it kneels.
- **The mercy has three steps.** After two falls the Grace takes the last wave away, and those that rise are no stronger
  than any other. After a third fall the thorns stay down and the dark lets him pass. With only the first step, a
  one-wave ring could hold a struggling player forever, and the walker died at one for 25 minutes.
- **Smaller waves** in the later rings (the table in §2 is the built one).
- **Sounds:** the existing cues.

### Testing it
- `-DBDTest="12:ambush=Ash2"` puts Auren in a ring, in a game or in Play-in-Editor. `walk=careful` plays a whole region
  and logs `DBDAmbush START/WAVE/CLEAR/FELL/GRACE/PASS` and a `WALK PACE` line (travel, fight, share).
- Checked in Play-in-Editor: the ring, the risen, the status panel and the "Drive back the dark · 8 remain" objective all
  show.
