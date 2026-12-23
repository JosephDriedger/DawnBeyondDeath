# Dawn Beyond Death — World & Map Plan

**Status:** Implemented as a first playable pass. All four regions are generated in C++ (`Source/DawnBeyondDeath/World`)
from the plans below, stream in 128 m chunks, and can be flown with `Tools/world/survey.py`. Landmarks are present and
recognisable; interiors, encounters, the story director and the finer set-piece behaviours are still to come (see the checklist
in section 6). Companion to [GDD.md](GDD.md), [STORY.md](STORY.md) and
[DIALOGUE.md](DIALOGUE.md).

Concept art lives in [`Concept/`](../Concept/).

---

## 0. Ground rules for every region

### 0.1 Scale
Each region is **large** and built for wandering. The game is still linear (region → region), but inside a
region the player chooses where to go, and most of the interesting things are off the main road.

| Region | Playable footprint | Vertical range | Straight-line crossing (jog, 4 m/s) | Full exploration |
|---|---|---|---|---|
| Ashen Rise | 3.2 × 3.2 km | −30 m … +180 m | ~13 min | 90–120 min |
| Veilwood | 3.2 × 3.2 km (dense; ~40 m canopy, 90 m titans) | −10 m … +95 m | ~13 min (in practice 30+; false paths) | 90–120 min |
| Cathedral of Silence | 2.4 × 2.4 km precinct, ~14 levels of interior | −70 m … +190 m | ~10 min | 90–120 min |
| The Breaking Dawn | 4.0 × 2.0 km (long approach) | 0 … +140 m | ~17 min | 40–60 min |

Auren's speeds: walk 2 m/s (low Light), jog 4 m/s, sprint 7 m/s (Light > 60% only).

### 0.2 Coordinate convention (all regions)
- Origin (0,0) = centre of the region. **X+ = east, Y+ = north, Z+ = up.** Units in the code are centimetres;
  this document uses **metres**.
- The player always enters at the **south** and leaves at the **north**, except the Cathedral (enters east, leaves
  west — the sun-less "wrong way round" for a place built to face the dawn) and the Breaking Dawn (enters south-west,
  ends at the cliff in the north-east).
- The horizon in the direction of travel always carries a **beacon** (see 0.4) so the player is never lost
  without also being led by the nose.

### 0.3 Generation approach (for the code stage)
Worlds are **data-driven and procedural, not hand-placed**, so they can be this big:
- A **region definition** (height function + biome mask + a list of authored **Landmarks/POIs** + paths) fully
  describes a region. Same seed → same world.
- The world **streams in 128 m chunks** around the player (radius ~800 m; fog hides the edge). Chunk contents
  (terrain, scatter props, encounters, lights) are generated deterministically from the chunk coordinate.
- **Landmarks** are hand-authored generators (colossus, cistern, drowned chapel, nave…). **Filler** (dunes,
  ruined blocks, dead trees, boulders, roots) is scattered by density maps so the space between landmarks is
  never empty but is never a copy-paste either.
- Everything is built in C++ from generated geometry and code-created materials — no per-region hand-built
  levels — and every region reads the same **MPC_WorldState** so Light, Repentance and Grace can restyle it live.

### 0.4 Wayfinding without markers (no quest markers, no HUD arrows)
*Superseded in part (2026-11-23): at the user's request each region has an objective panel and a gold waymarker that walks
the road ahead of Auren (`FDBDRegionDef::Objectives`, `DBDObjectives`). The world-side wayfinding below still does the
work; the marker confirms it. Since 2026-12-19 the road also carries the story: every beat the ending leans on is on it,
in story order, and named by an objective ([STORYPATH.md](STORYPATH.md)).*

1. **Beacons** — one tall, unmistakable silhouette at the far end of the route (see each region).
2. **Shrines** — warm lights. Auren always sees the next shrine before his Light runs out (see 0.6).
3. **Roads** — an old paved way always exists; it is the safe (but not shortest, and not richest) route.
4. **Sound and light** — Soren's stillness draws the ambient sound toward him; the ember-glow sits in the direction of travel.
5. **Echoes** — a walking Echo of Auren shows the path at key junctions and then fades.

**As built (2026-10-03), checked from eye height at six points per region:**
- **The way on is where pale light rises.** Every gate has a pillar of pale light over it (`ADBDRegionActor::BuildWayOn`),
  like the Breaking Dawn's light at the end of the world. A gate that waits on a story beat keeps its pillar dark until then.
- **Lamps mark the true road in gold** (`DBDSection::Lamp`, the lantern's colour in every region). Veilwood's Lantern Road
  has one every 18 m, alternating sides, so through the fog the next two or three always show; Auren wakes on that road.
- **Veilwood's north sky is brighter**, so the canopy gaps show which way the Root Cathedral lies.
- **Story beats that matter are not skippable.** The Cathedral's west doors stay shut until Soren's revelation and say where to
  go ("Something waits at the altar, at the east end of the nave"); the revelation's trigger spans the nave. Lines that only make
  sense afterwards wait for it too (`RequiresBeat` on gates and dialogue triggers).
- **Abilities are never silent.** If a region's safety net grants one the player walked past (going round the Debris Arch), the
  HUD names it and its key a few seconds after arrival.

### 0.5 What exploration gives (no collectibles, no lore logs — GDD §8)
| Reward | What it is | Where it shows up |
|---|---|---|
| **Shrines** | A pocket of permanent grace: Light recharges, ground is holy, resurrection anchor | 5–7 per region |
| **Echo memories** | A translucent past-Auren replays a fragment; short text captions | 4–6 per region (optional ones are the reward for looking) |
| **Vistas** | A climbable high point that reveals the region, its ruin, and the next landmark | 3–5 per region |
| **Grace events** | Unearned, authored, quiet: something opens/clears/lights | 2 per region (one is off the main road) |
| **Secrets** | A hidden shrine, a still Corrupt, a sealed room with a memory; never a stat | 3–5 per region |
| **The world changing** | Freed Corrupts and shrines visibly restore the area they're in | everywhere |

There are **no numbers, no pick-ups, no XP**. What you find is a *place*, a *memory*, or *rest*.

### 0.6 Light pacing across a large world
The existing prototype drains Light at 1.5 %/s, which empties the bar in about a minute — fine for a small
arena, impossible for 3 km of exploration. The large worlds need the following (tunable per region):

| Situation | Drain | Time to empty from full |
|---|---|---|
| Open ground (region ambient) | 0.10 – 0.15 %/s | ~11–16 min |
| Dark zone (Veilwood interior, Cathedral crypt) | 0.30 %/s | ~5.5 min |
| Lurker within 2 m | +0.5 %/s each | — |
| Beam active | 8 %/s | ~12 s |
| Sanctuary / shrine ground | 0, and recharge 20 %/s | — |

Shrines are placed so that from any point on the main road the nearest shrine is **≤ 600 m** away (about 2.5 min
at jog speed), and shrines off the road are 250–500 m off it. Death is not punishment; running dry mid-region
simply resurrects at the last shrine, drops an Echo, and reveals something.

### 0.7 Enemy budget (chunk density, not counts)
- **Lurker packs**: 3–5, patrol radius 60 m around a "nest" prop; ~1 nest per 0.25 km² in Ashen Rise, ~1 per 0.15 km²
  in Veilwood, ~1 per 0.2 km² in the Cathedral. No nest inside 40 m of a shrine.
- **Corrupts**: authored placements, always a small *scene* (kneeling, guarding, weeping, at a shrine). Never in Ashen Rise.
- Sanctuary and shrine ground **absolutely repel** darkness (already implemented: `bIsAtShrine`).

---

## 1. ASHEN RISE — "the world mid-collapse"

**Size 3.2 × 3.2 km · Enter south (0, −1500) · Exit north (0, +1500) · Beacon: the Ember Spire (north)**

### 1.1 Feel
Ash falls constantly. No sun; the sky is charcoal with a dull ember-glow on the northern horizon where the
world is still burning down. The land is a vast rise — a long slope of ash dunes climbing north from the
crater to the escarpment at the gate — cut by ravines and studded with the wreckage of something enormously
grand. It is **mid-collapse**: slow fragments of masonry hover and turn in the air; every few minutes a distant
structure gives way with a long, dry roar and a plume.

Palette: soot black, ash grey (#3A3836), ember orange (#A8481E) only in cracks and on the horizon, Auren's
gold-white as the one warm colour that moves.

### 1.2 The map (metres; N up)

```
                                   N
     -1600        -800         0         +800       +1600
 +1600  ┌──────────────────────────────────────────────────┐
        │                        ▲ EMBER SPIRE (beacon)      │
 +1400  │                 ╔══ GATE OF ASH ══╗                 │  L exit
        │                 ║   switchbacks    ║                 │
 +1200  │        ★J        ╚══ DEBRIS ARCH ═╝  (Grace 2)       │  K
        │   HOLLOW GROVE ✦                                      │
 +1000  │                                                       │
        │                              ▲SOREN'S RIDGE (I)  ✦   │
  +800  │       ┌─EMBER QUARTER (H)─┐   ridge, +80 m           │
        │       │ streets, plaza ★  │        CINDER FIELDS (I) │
  +400  │       └───────────────────┘  ░░░░ glassed plain ░░░░ │
        │                                                       │
    0   │  ╔══ CENTRAL RUINS HUB (D2) ══╗      FALLEN COLOSSUS │
        │  ║  cathedral-of-nothing shell ║       (G)  ★ wing    │
 -300   │  ═══ SUNKEN AQUEDUCT (E) ═══════ 1.4 km arcade ═══    │
        │      UNDERCROFT (F) ▼ -25 m                            │
 -550   │            ╔═ BROKEN COLONNADE / LURKER ARENA (D) ═╗    │
        │            ║  sealed passage (N wall) — Grace 1     ║    │
 -900   │  ECHO ALCOVE ★ (C)                 WATCHTOWER ▲(M)     │
        │       PROCESSIONAL WAY (road, ↑ north)                 │
 -1150  │ ░░░░░░░░ ASH STEPS (B): dunes, first Lurkers ░░░░░░░░ │
        │                                                        │
 -1400  │                 ◎ RESURRECTION CRATER (A) ★ sanctuary  │
 -1600  └──────────────────────────────────────────────────────┘
        ★ shrine   ✦ Echo memory   ▲ vista   ◎ spawn
```

### 1.3 Landmarks

| # | Name | Position (x, y, z) | What it is | Purpose |
|---|---|---|---|---|
| A | **Resurrection Crater** | (0, −1400, −6) | 120 m glassed bowl, a ring of cracked pavement, a shattered altar-ring where the first shrine (S1) grows. *As built:* S1 stands 7 m west of where he wakes, so its glow fills his Light while he rises - the first lesson in what a shrine is for, and where he returns if he dies before kneeling anywhere. | STORY Scene 1 & 2; safe onboarding |
| B | **Ash Steps** | (±1200, −1250…−900) | Dune fields with sparse bone-white dead trees; first Lurkers pacing at the light edge. Leads to the Processional Way. | Teaches Light through Lurker behaviour |
| — | **Processional Way** | x≈0 from y=−1350 to +1350 | The old paved road; toppled, headless angel statues every 60 m; the safe spine of the region. | Spine / wayfinding |
| C | **Echo Alcove** | (−700, −950, −8) | Half-buried chapel cave; a stone where the first Echo walks, pauses, continues. Shrine S2 inside. | STORY Scene 2: first Echo. Optional Echo memory #1 |
| M | **Watchtower** | (650, −900, +38) | Leaning ruined tower, climbable; first vista. | Shows the crater, the road, the colossus |
| D | **Broken Colonnade (Lurker Arena)** | (0, −550, 0) | A 240 m court of ~60 toppled columns; 5 Lurker packs; very likely first death. **Sealed passage** in the north wall. | STORY Scene 4: first death. **Grace 1** |
| E | **Sunken Aqueduct** | (−900…+500, −300, +18 top) | A 1.4 km arcade over a dry ravine. Walk the top (exposed, vistas) or the ravine floor (nests). A collapsed span leads down. | Long traversal set-piece; alternative route around the sealed passage |
| F | **The Undercroft** | (−600, −350, −25) | Cistern halls under the aqueduct: pillared, dry, echoing. Shrine S3, Echo memory #2 ("a hand held out"). | Risk/reward, first "inside" |
| G | **The Fallen Colossus** | (700, −100, +25) | A 260 m fallen giant Angel, on its side in a sea of ash. Climb the hand, cross the chest cavity (light falls through the ribs), reach the raised wing. Shrine S4 on the wing. | **The** landmark; best vista; visible from the crater |
| H | **Ember Quarter** | (−15, +430, road level) | A collapsed district: streets, 2–3 storey shells with enterable rooms, a dry fountain plaza, hanging laundry-cloth still burning slowly. Shrine S5 in the plaza. **On the Processional Way** (moved 2026-12-19 from (−1100, +400), 1.1 km off the road): the road is its main street, the plaza opens on its west side, and Soren laughing (SOREN.md beat B) plays where the road crosses it. | Memory on the road; danger |
| I | **Cinder Fields / Soren's Ridge** | (400…1300, +300…+900), ridge (1100, +800, +80) | A glassed plain fissured with ember-cracks, obelisks for cover. The ridge rises on its east edge. | STORY Scene 3: **Soren watches** |
| J | **Hollow Grove** | (−400, +900, +6) | Bone-white dead trees around a still pool; beyond it the **Empty Choir** — rows of stone benches facing north with empty armour on them. Shrine S6. | Quiet, eerie; hidden lore in the world |
| K | **Debris Arch** | (0, +1250, +30) | An enormous arch blocked with rubble. | STORY Scene 5: **Grace 2** — light descends, the stones settle, a path opens |
| L | **Gate of Ash** | (0, +1500, +75) | Switchback ascent up the escarpment to the threshold; ash gives way to dark growth. | Exit → Veilwood (Scene 6) |
| Beacon | **Ember Spire** | (0, +1700, +160) | A tall broken tower on the far escarpment with an ember glow at its crown. | Always visible from the road |

### 1.4 Routes
- **Main road (≈ 3.1 km, ~12 min):** Crater → Ash Steps → Processional Way → Colonnade (die once / Grace 1) → Central
  Ruins Hub → Ember Quarter (Soren laughing) → Soren's ridge sighting → Debris Arch (Grace 2) → Gate of Ash.
- **West loop (optional, ~+35 min):** Echo Alcove → Aqueduct → Undercroft → Hollow Grove → back on the road.
- **East loop (optional, ~+25 min):** Watchtower → Colossus → Cinder Fields → Soren's ridge.
- **Alternative to the sealed passage** (so a player who never dies is never stuck): the Aqueduct/Undercroft
  route re-emerges north of the Colonnade. Additionally, Grace 1 also fires on a **time gate** (10 min in-region) and
  when Light first drops below 15 %.
- *As built (2026-10-04):* the sealed arch stands where the road meets the Colonnade's north wall, and its stones
  (`ADBDSealedPassage`, `FDBDRegionDef::Seals`) grind down into the ground as Auren comes within 35 m, or after his
  first death in the region, whichever is first - so the road is never shut. Before this the road ran into the solid
  wall 50 m from an arch that never opened (found by the test walker). The time gate and the Light trigger are not built.

### 1.5 Story beats → places (STORY.md Act One)
1. *The Resurrection* — Crater, rising from the ground; ash, first breath.
2. *First Steps* — first Echo at the Echo Alcove stone; Lurkers pacing on the dunes.
3. *Soren Watches* — cutscene when Auren first crosses the Cinder Fields' western edge (or from the road as he
   passes the ridge): Soren stands on the ridge, turns, walks into the dark. **Lurkers freeze while Soren is visible.**
4. *First Death* — Colonnade. Memory flash (two figures in light); sealed passage cracks open.
4b. *Laughing* (SOREN.md beat B) — the Ember Quarter's fountain plaza, on the road, a minute before Soren watches from
   the ridge: the warm man first, then the cold one.
5. *Grace: Ashen Rise* — Debris Arch.
6. *Exit* — Gate of Ash.

### 1.6 Secrets (optional)
- **Sinkhole wells** — lights glow below; a ladder-less descent into the Undercroft's lower vault (shrine S3b).
- **The Weeping Statue Garden** — 12 headless statues on a terrace; stand at the centre with Light > 80 % and a pale rain of light falls (a small unearned Light restore, once).
- **Colossus eye** — climb into its head from the wing: a chamber where the ember-light comes through the eye; Echo memory #4.
- **The Last Lamp** — a lamp still burning in a buried house in Ember Quarter; Repentance +.

### 1.7 Enemy plan
Lurkers only. Nests at: Ash Steps ×3, Colonnade ×5 (arena), Aqueduct floor ×4, Undercroft ×3, the western ruins ×8 (where the Ember Quarter stood),
Cinder Fields ×5 (wandering), Hollow Grove ×2 (light-averse: keep to the edges). Roaming packs of 3 between
regions at low density. No nests within 40 m of shrines.

### 1.8 Environmental storytelling
Headless statues (faces removed *on purpose*); scorched wing-feathers in drifts; armour with no one in it; a
long line of footprints from the crater going north (Soren's, earlier); scratch-marks counting days inside the Undercroft.

---

## 2. VEILWOOD — "the forest does not want to be navigated"

**Size 3.2 × 3.2 km · Enter south (0, −1500) at the Threshold Thicket · Exit north (0, +1400) through the Root Cathedral · Beacon: the Lantern Titan (a hollow tree whose canopy glows pale)**

### 2.1 Feel
A forest consumed — growth gone wrong: trunks that corkscrew, roots like drowned cables, canopy so dense
it is a ceiling. Fog hangs at knee height and thickens in low ground. Visibility is 60–120 m. Light drains
twice as fast here (§0.6). There is pale, sickly **bioluminescence** — spore-clouds, glowing bracket fungi,
threads of light in the bark — that is *not* comforting.

Palette: blue-black, deep teal (#0B1512), bruised violet (#6A4C9C), bioluminescent cyan-green (#5FE0B0).
The only warm light is Auren and shrines.

**Repentance response (Pillar 4):** high purification ⇒ shafts of pale light through the canopy, fog thins
to knee-height, the glow turns warm; low ⇒ canopy closes, fog rises to the chest, the trunks lean in.

### 2.2 The map

```
                                   N
 +1600  ┌───────────────────────────────────────────────┐
        │              ROOT CATHEDRAL (K) — exit gate     │  ★
 +1300  │        WITHERED ORCHARD (J)  ★   corrupts       │
        │  STANDING STONES (I) ✦                          │
 +1000  │                                                 │
        │                         SPORE MARSH (H)  ★     │
  +700  │   CANOPY WALK (F, +30 m) ═══════════════╗       │
        │                                          ║       │
  +300  │     KNEELING GROVE (B2) — Soren's test  ✦        │
        │  DROWNED CHAPEL (D) ✦    LANTERN TITAN (E) ▲     │
    0   │       (black pool)         hollow, spiral ramp   │
 -300   │        THE TANGLE (B) — root corridors, false paths│
        │      ★ Lantern Clearings (C)                     │
 -800   │     LANTERN ROAD (G) ────── half-swallowed       │
        │                                                  │
-1300   │              THRESHOLD THICKET (A)                │
-1600   └───────────────────────────────────────────────┘
```

### 2.3 Landmarks

| # | Name | Position | What | Purpose |
|---|---|---|---|---|
| A | **Threshold Thicket** | (0, −1450) | The seam between ash and growth: grey-black roots over ash drifts. | Arrival |
| G | **Lantern Road** | spine, south→north | An old road swallowed by roots; iron lamp-posts that light up as Auren nears (never fully). Branches into false roads that loop back. | The true way; wayfinding |
| C | **Lantern Clearings** (×5) | roughly every 500 m | Circular clearings with a stone lantern-shrine. | Rest / respawn |
| B | **The Tangle** | (−200…+400, −500…−100) | Maze of root corridors and low ground fog; the classic "false paths" zone. | Navigation challenge; Lurker nests ×8 |
| B2 | **Kneeling Grove** | (150, +300) | A clearing where a large Corrupt kneels facing a tree. First purification choice. **Soren appears here and intervenes.** | **Soren speaks for the first time.** Tests Auren |
| D | **Drowned Chapel** | (−900, −200) | A half-sunken chapel in a black pool; wade in. (Its memory — Auren & Soren lighting a lantern together, SOREN.md beat A — plays at the first Lantern Clearing on the road since 2026-12-19.) | Optional: the Bell-ringer, the Mirror |
| E | **The Lantern Titan** | (300, 0, +90) | A hollow tree 60 m across; a spiral ramp climbs its inside to a canopy platform. | Best vista; **Beacon**; secret Echo (#2) at top |
| F | **Canopy Walk** | y≈+700, z≈+30 | Root-bridges between titans at 30 m. Bypasses ground mazes; exposed. | Second layer; fast route for a bold player |
| H | **Spore Marsh** | (900, +900) | Glowing swamp, slow movement, heavy Lurker presence; hidden shrine. | Optional danger/reward |
| I | **Standing Stones** | (−1000, +700) | 12 monoliths carved with angels. (Its memory, Teaching, plays at the Lantern Clearing below the Titan, on the road, since 2026-12-19.) | Optional place |
| J | **The Withered Orchard** | (700, +1200) | Rows of dead fruit trees, ghostly; a group of Corrupts ("harvesters") standing still among the rows. | Moral set-piece (purify a group) |
| K | **The Root Cathedral** | (0, +1400) | A natural nave of roots and trunk-pillars — foreshadowing the real Cathedral; the exit gate is a door of grown wood and stone. | Exit → Cathedral |
| Grace 3 | **The Fork** | (−15, +985) | The road divides at the fifth Lantern Clearing: the true road runs on north under gold lamps, a false one turns north-west under lamps long gone out, and Lurkers come down it. A Corrupt kneeling between the ways rises and steps into their path — unasked. | **Grace: Veilwood** (Light Step) |

### 2.4 Corrupt scenes (10, all authored)
1. **Kneeling Grove** — kneels before a tree; Soren watches; the first purification. 2. **The Sentry** — stands
still on the road north of the grove, turns to follow. 3. **Weeping Pair** — two Corrupts embracing. 4. **The Sleeper** —
lying at the fourth lantern, north of the grove; leave or free. 5. **Orchard Harvesters** ×4. 6. **The Bell-ringer** — rings a
rotted bell in the chapel. 7. **The Guardian** — under the Canopy Walk, off the road. 8. **Drowned**
— in the pool, only the head above water. 9. **The Mirror** — faces a still pool, will not look up. 10. **The Fork Corrupt** — Grace event.
Each can be **destroyed** (Pulse — quick, Repentance ↓; stays dark, dissolves into dark particles) or **purified** (Beam held to 0 —
Repentance ↑). **Purification changes the Corrupt's colour:** the dark violet-grey armour bleeds to warm white-gold from the gold
ember in the chest outward (a `Restoration` 0→1 material parameter), a flash of who they were shows, then they dissolve into light
and the ground around them restores. Freed Corrupts that appear later (the Breaking Dawn's Last Road) use the restored palette.

### 2.5 Story beats → places
- First Corrupt + purification choice: Kneeling Grove. **Soren intervenes** (see DIALOGUE.md §2).
- Memories of Auren & Soren together, on the road: the Oath at the first Lantern Clearing, Teaching at the clearing
  below the Titan (both before the grove, so Soren's first words land on a man the player has seen).
- Grace 3: The Fork.
- *As built 2026-12-19* ([STORYPATH.md](STORYPATH.md) §3.2): the first Corrupt on the road is the Kneeling Grove's; the
  Sentry and the Sleeper wait north of it; Soren's later lines wait until he has spoken there.

### 2.6 Secrets
The hidden shrine in the marsh; a **still Corrupt** at the Titan's roots who was never hostile; a tunnel under the
Root Cathedral; a lantern that only lights when Auren has purified at least 3 Corrupts.

---

## 3. CATHEDRAL OF SILENCE — "the architecture holds the record of the fall"

**Size 2.4 × 2.4 km precinct, ~14 vertical levels · Enter east gate (+1150, 0) · Leave west gate (−1150, 0) · Beacon: the silent Bell Tower (+180 m)**

### 3.1 Feel
A cathedral built for a sun that rises where the world is not. The scale is inhuman: pillars 8 m thick, a nave
vault that disappears into black at 120 m, doors 30 m tall. **Everything echoes** — the silence *between* the
echoes is the point. Frozen angelic forms are embedded in every wall, some mid-fall, some mid-reach; empty
pedestals line the halls; the glass is gone from the windows and only stone tracery holds the dark.

Palette: cold stone blue-grey (#1B1F2A), lead-black shadows, thin shafts of pale gold-white from broken
vaults, Auren's gold, and the pale glow of the forms when they wake. No greens, no fire.

**Repentance response:** high ⇒ some frozen forms have dissolved, replaced by lighter stone; the shafts widen;
low ⇒ every form remains and the cathedral feels more complete in its desolation.

### 3.2 The map (ground-floor plan; N up)

```
                                  N
        west gate                                  east gate (entry)
   -1200 ┌───────────────────────────────────────────────────────┐
         │  CLOISTER  ┌──────────── TRANSEPT ─────────────┐ CLOISTER│
         │  COURT W   │  WEIGHING HALL     CHAPTER HOUSE  │  COURT E│
    +600 │  (dead     │   (I)               (M1 ✦)         │ (dead   │
         │  garden)   │                                    │ garden) │
         │            │        ╔═══ THE NAVE ═══╗          │         │
      0  │◄── exit ── CHOIR ═══ ║  400 m × 80 m  ║═ ALTAR ═► ENTRY ══►
         │            │ (loft)  ╚═════════════════╝ (M3 ✦)  │  PLAZA  │
         │            │                                    │ OF THE  │
   -600  │  LIBRARY   │  REFECTORY        BELL TOWER ▲     │ KNEELING│
         │  OF NAMES  │  (kitchens)        (base)          │         │
         │            └────────────────────────────────────┘         │
   -1200 └───────────────────────────────────────────────────────┘
   Below:  CRYPT L1 (-30 m): OSSUARY OF LIGHT · CRYPT L2 (-60 m): THE PASSING DOOR (M2 ✦)
   Above:  TRIFORIUM (+30) · CLERESTORY (+60) · FLYING BUTTRESS WALKS (+90) · BELL TOWER (+180) · ROOF (+110)
```
Note: the player enters from the **east** and Soren's revelation happens at the **altar in the east end of the
nave**, meaning the player has to travel *through* the cathedral toward the altar and then *away* from it —
towards the west gate — after learning the truth. (The plan lists the altar at the east end; the plaza
is the entry court. Coordinates below are metres.)

### 3.3 Landmarks

| # | Name | Position (x,y,z) | What | Purpose |
|---|---|---|---|---|
| — | **Plaza of the Kneeling** | (+950, 0, 0) | A vast forecourt of thousands of empty pedestals in rows, a great stair up to the door. | Arrival; scale |
| — | **Eastern Gate** | (+1150, 0) | 30 m doors, ajar. | Entry |
| CE/CW | **Cloister Courts** | (±800, ±500) | Four colonnaded courts with dead gardens; one **white flower** that survives if Repentance is high. | Quiet space; Repentance readout |
| I | **Weighing Hall** | (+200, +550) | Hall of giant scales; empty pans. | Puzzle-free wander; Lurker nests |
| M1 | **Chapter House** | (+560, 0) | Octagonal room on the processional way, a door east and west; the road runs through it. **Echo memory 1 — The Vigil**: Auren and Soren keep watch as Soren's death approaches. (Moved 2026-12-19 from (+400, +550).) | Cathedral memory 1 |
| Nave | **The Nave** | (0, 0…, 0) | The 400 m × 80 m central hall, columns in double rows, frozen forms in the walls. The main axis. | Central spine |
| — | **Altar of Passing** | (−? see §3.4) | The chancel at the end of the nave, an empty stone altar under the vault's largest oculus. | Revelation scene |
| T | **Bell Tower** | (+350, −550, +180) | 400-step climb; vistas of the whole precinct; the bell is silent (clapper removed). **Grace 4 hint.** | Vista; beacon |
| L | **Library of Names** | (−700, −550) | Stacks of stone tablets, each with a name scratched out. A labyrinth. | Exploration; Lurker/Corrupt nests |
| R | **Refectory** | (+50, −550) | Long tables, hollow armour seated. | Environmental storytelling |
| C1 | **Ossuary of Light** | (−200, −250, −30) | Crypt L1: alcoves where light once was stored; shrine. | Shrine; secrets |
| M2 | **The Passing Door** | (+400, −22, 0) | A door filled with light, standing alone beside the processional way, facing it: it opens onto nothing. **Echo memory 2 — The Refusal**: Soren steps back from the door. (Raised 2026-12-19 from Crypt L2, 266 m off the road and 62 m down.) | Cathedral memory 2 |
| M3 | **The Altar** | (−? / east end) | **Echo memory 3 — The Fall**: Soren takes Auren's light; Auren goes dark. | Cathedral memory 3 → **Soren's revelation** |
| Ch | **Choir & Loft** | (−600, 0, +30) | Triforium walkway above the west half. | Exit staging |
| WG | **Western Gate** | (−1150, 0) | Exit → Breaking Dawn. | Exit |

### 3.4 Order of play (three sequential memories, then the revelation)
*As built 2026-12-19 ([STORYPATH.md](STORYPATH.md) §3.3):* the memories are not gated by locked stairs; they are
in story order **on the processional way**, so walking it plays them in order: east gate → Plaza (ambush) → the
plaza's west steps (**the Sickness**, SOREN.md beat F) → the way (ambush) → the Chapter House (**the Vigil**) → the
Passing Door (**the Refusal**) → before the altar at the nave's east end (**the Fall**) → Soren, already there (**the
revelation**; the west doors open) → the two plinths (his regret) → the choir (ambush; **Grace 4**, Sanctum) → west
gate (ambush). The plan below is kept for its intent.

The cathedral has one **required spine** and a large amount of optional space around it:
1. East gate → Plaza → (free exploration of cloisters/halls) → **Memory 1** at the Chapter House (required to unlock the
   Crypt stair).
2. **Memory 2** at the Passing Door in Crypt L2 (required to unlock the Altar).
3. **Memory 3** at the Altar → Soren appears and speaks at length (the revelation, DIALOGUE.md §3).
4. **Grace 4**: the frozen forms illuminate briefly and scatter the Lurkers (fires during/after the revelation).
5. West gate.

*Layout note:* so the story reads correctly, the Altar sits at the **east** end of the nave (behind the entry
plaza's great door there is a second door: the nave is entered from its *west* side). In practice the geometry
is: enter east plaza → walk the perimeter cloisters westward → enter the nave from the west → walk east to the Altar
→ revelation → walk back west through the nave → west gate. That way Auren crosses the entire cathedral twice
(once with the questions, once with the answer) and sees everything in a different light — the forms
lit, the Lurkers gone.

### 3.5 Secrets
Reliquary vault (behind the Library), a still Corrupt praying in the choir loft, the roof walk over the void, a
buried bell in the crypt, the empty pedestal that is *Auren's*.

### 3.6 Enemy plan
Lurker nests in Weighing Hall, Library, Refectory, Crypt L1; Corrupt scenes (6): the choir, cloister court,
altar steps, library, refectory, bell tower base. Corrupts here are more numerous and stand among the frozen forms.

---

## 4. THE BREAKING DAWN — "between states"

**Size 4.0 × 2.0 km · Enter south-west (−1800, −800) · Cliff at north-east (+1800, +600) · Beacon: the light on the horizon (it grows)**

### 4.1 Feel
The world is on the edge of something and has not arrived. A long open approach across a high plateau of ash
that is slowly, visibly turning into ground: grey giving way to pale green shoots, the sky bruising from
charcoal to rose to the first thin gold. The proportion is decided by **Repentance at entry**.

Palette: ash-violet → rose (#B4667A) → gold (#F4B36A) at the horizon; Auren's gold now *matches* the sky.

### 4.2 Map

```
                                   N
  +600   ┌──────────────────────────────────────── DAWN TERRACE ★─┐ cliff (NE)
         │                                       ╱ final confrontation│
  +400   │                        THE LAST ROAD ╱  (200 m ring of     │
         │                     ╱╱╱╱╱╱╱╱╱╱╱╱╱╱     broken pillars)     │
  +100   │       MEMORY LAKE (still ash-water)   ╱                    │
         │      ✦             HALL OF THRESHOLDS                       │
  -200   │    ╱╱╱╱╱╱╱╱╱╱╱╱╱╱╱╱ (series of arches, each brighter)       │
         │  WATCHERS' TERRACE ▲ (looking back at the Cathedral)        │
  -600   │                                                            │
         │ ◎ arrive (Cathedral gate behind)                            │
  -800   └────────────────────────────────────────────────────────────┘
```

### 4.3 Landmarks
| Name | What |
|---|---|
| **Watchers' Terrace** | First view: the Cathedral behind, the whole road ahead. |
| **Hall of Thresholds** | A row of 9 arches, each with a little more light through it; walk through them in order. |
| **Memory Lake** | Reflective ash-water beside the Hall of Thresholds; Auren's Echoes walk on the far shore (all of them, one for each death). Long along the road and narrow across it (220 × 90 m), so the Echoes are 70–110 m away and in view, between the arches, simply by walking on. Knee-deep: it can be waded, and the lake's shrine stands on the far shore where the Echoes pass. |
| **The Stillness** | A quiet field with a single tree; nothing hostile; a moment. |
| **The Last Road** | 3 km of road, straight, gradually bright. Freed Corrupts stand along it as figures of light (one per purification), fading as Auren nears. |
| **Dawn Terrace** | 200 m ring of broken pillars at a cliff edge; Soren waits. The fight cannot be won; the dawn breaks. |

### 4.4 Ending states
- **High Repentance — The Passing:** sky and ground brighten; Soren looks at the dawn and at Auren and passes into it; Freed Corrupts dissolve in the distance; the Cathedral's forms go pale and gone; Auren stands in the first real light.
- **Low Repentance — The Destruction:** Soren rises against the dawn; the light consumes him violently; the sky is bright but cold; some forms remain; the restoration is partial.
- Both close on **the same image**: Auren, alone, standing in the dawn.

### 4.5 Enemies
A few remnant Lurkers in the first third, then none. After the Grace event, none.

---

## 5. Cross-region continuity

- **Shrines persist** across levels (already implemented via `UDBDGameInstance`).
- **Repentance persists** across levels and drives world response in every region.
- **Purified Corrupts** leave a restored patch that *stays restored* if Auren returns.
- **Echoes**: every death drops an Echo in the region; in the Breaking Dawn all of them appear on the far shore of Memory Lake (`ADBDEchoShore`): one for each fall of the whole journey, carried through the gates and the save, up to 40 at once; a fall in the Dawn itself joins them. No falls, an empty shore. They walk the way Auren walks, round without end; they cannot be touched, and nothing is said about them.
- **Soren**: appears **once** per region (Ashen Rise silent on the ridge; Veilwood at the Kneeling Grove; Cathedral at the Altar), then the Dawn Terrace.

## 6. Implementation checklist (what the code stage will build from this)
- [x] Region definition data structures (height fn, ground colouring, landmark generators, shrine / nest / Corrupt / gate lists) — `FDBDRegionDef`
- [x] Chunk streamer (128 m chunks, radius ~770 m, worker-thread generation, async collision cooking, low-detail horizon mesh) — `ADBDRegionActor`
- [x] Procedural geometry kit (terrain, columns, arches, walls, stairs, vaults, statues, tubes/roots, dead trees, rocks) — `FDBDMeshBuilder`
- [~] Materials: generated by `Tools/world/make_materials.py` (terrain, structure, emissive, water, beam, sky, particle + per-region instances). Not yet driven by MPC_WorldState
- [~] Per-region atmosphere (sky dome, fog, sun + fill light, drifting motes). Repentance / Light response still to wire
- [~] Landmark generators: Ashen Rise (crater, echo alcove, watchtower, colonnade, aqueduct, colossus, ember quarter, obelisks, hollow grove, debris arch, gate, Ember Spire), Veilwood (lantern clearings, chapel, Lantern Titan, standing stones, orchard, root cathedral, canopy walk, marsh), Cathedral (nave, plaza, gates, cloisters, halls, bell tower, library, crypts, choir), Breaking Dawn (terrace, thresholds, lake, stillness, last road, dawn terrace). Undercroft interiors, the Debris Arch rubble and other dynamic set-pieces are still static
- [x] Encounter spawners: shrines, Lurker nests (never within 40 m of a shrine), Corrupt scenes, exit gates
- [~] Story director (`UDBDStoryDirector` + `FDBDRegionDef::SorenScenes`/`GraceEvents`/`CorruptGraceScenes`) — Ashen Rise's Soren Watches (Scene 3), Grace 1 (Scene 4/5), Veilwood's Soren Intervenes (Scene 9, canon line at the Kneeling Grove), Veilwood's Grace 3/Scene 10 (the ForkCorrupt rises and steps into the blocking Lurkers - `ADBDCorruptGraceScene`), the Cathedral's Soren's Revelation/Scene 14 (all four canon lines, `SorenScenes` now supports a spoken line sequence via `ExtraLineIds`) plus Grace 4/Scene 15 (`ADBDLightGraceEvent` now optionally speaks a line alongside its Light restore), and the Breaking Dawn's Scene 18 opening (Soren waits at the Dawn Terrace, speaks the canon line, then `SorenScenes` can now call `ASorenCharacter::BeginBossFight()` instead of having him walk off, via `bBeginBossFightAfterLines`) are wired. The Cathedral's revelation fires on reaching the Altar; since 2026-12-19 the Fall's trigger is on the road 50 m before it, so Echo 3 plays first (STORYPATH.md).
  - `ASorenCharacter` already has the boss-phase state machine in C++ (`Phase`, `BeginBossFight`, `ScriptedLossThreshold`, `OnScriptedLossTriggered`, `OnFinishingMoveStarted`, `OnFightResolved`) from an earlier pass, but per its own header comment the moment-to-moment attack AI during `Engaged` is Blueprint's job (`BP_Soren`), unverified from this pass. Still not wired: that attack AI (if missing), Auren's scripted-loss reaction, Grace 5/the dawn (Scene 19), and both endings (Scene 20a/20b). Region-transition beats are also not wired.
- [x] Memory Lake's Echoes (`FDBDRegionDef::EchoShores` / `ADBDEchoShore`, 2026-12-21) — figures only (Auren's mesh, the ghost material, the walk clip; no pawn, no collision), brighter and a little larger the farther the camera is, life size beside him. The lake was rebuilt for them: its old basin was too shallow for its water, which hung in the air on the south-west side, and covered the lake's shrine by 3 m. To see any number of them: `-DBDTest="2:falls=7;3:tp=-205,-69,18"`
- [~] Echo memory vignettes (`FDBDRegionDef::MemoryEchoScenes` / `ADBDMemoryEchoScene`) — silent two-figure ghost-walk vignettes, reusing `BP_EchoActor` for the Auren ghost and a collision-disabled `BP_Soren` with the `MI_EchoGhost` material applied at runtime for the Soren ghost (no dedicated "ghost Soren" asset exists). Wired: Veilwood's Scene 8 (Drowned Chapel) and the Cathedral's three Scene 13 Echoes (Vigil/Refusal/Fall). These are approximate readings, not authored choreography. Story order comes from the road: since 2026-12-19 all three stand on the processional way in order (Chapter House, Passing Door, before the altar; STORYPATH.md), so walking it plays them in order. Ashen Rise has no memory Echo (WORLDS.md never calls for one there).
- [~] UI in C++ (`ADBDHUD` + `UDBDDialogueSubsystem`) — subtitles, death screen, pause and interact prompts are in; HUD vignette and title screen are not
