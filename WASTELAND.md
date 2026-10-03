# Dawn Beyond Death — The Wasteland Pass

**Status:** built 2026-10-03 (steps 1-4; see §7). Asked for: "a more apocalyptic environment for some of the worlds. Destroyed buildings
everywhere, like a wasteland. Chaotic environment for some." Companion to [WORLDS.md](WORLDS.md).

---

## 1. Which worlds, and why those

The four regions are one journey, and the apocalypse should read as a curve, not a uniform grey:

| Region | Now | After this pass | Why |
|---|---|---|---|
| **Ashen Rise** | Ash plains, a road of statues, scattered columns, one small district | **A burning city in collapse.** Broken apartment blocks and towers to the horizon, streets choked with rubble, craters, fires in the windows, debris still falling | It is "the world mid-collapse" (WORLDS.md §1). The first thing Auren sees should be the end of the world, loud. |
| Veilwood | Dense forest, the Lantern Road | Unchanged | Nature has already taken the ruins back: the quiet after. |
| **Cathedral of Silence** | Wide empty plazas, the nave, far walls | **A holy city shattered and frozen.** The precinct's buildings broken open, their pieces hanging in the air mid-fall, held by the silence | Chaos stopped in time is this region's idea ("Silence"): the same catastrophe as Ashen Rise, but held still. |
| Breaking Dawn | Open terrace, the light | Unchanged | The calm at the end only means something after the chaos. |

## 2. The building kit (generic, in `FDBDMeshBuilder`)

One generator, `RuinedBuilding(FDBDRuinSpec)`, used by any region:

- **Shell:** four facades, floor by floor: a sill band, piers between window openings, a head band. Ground floor has a door
  gap on one side, so the ruins can be entered.
- **Damage (0–1):** each bay of each facade breaks off at its own height (a jagged skyline), one corner is bitten out several
  floors deep, and the floors above a break are missing.
- **Floors:** slabs inside; on damaged floors some have dropped at one end and hang tilted.
- **Rebar:** thin bars sticking out of broken tops.
- **Lean:** the whole building tilts on its base (a tower caught going over).
- **Burning:** some window openings glow ember from inside.
- **Rubble skirt:** a ring of fallen blocks around the base.
- **Frozen (0–1):** instead of being gone, the broken pieces above each break are displaced up and out and *hang* there,
  turned as they fell. Used by the Cathedral.

Also: **rubble heaps** (pancaked floors) and **craters** with an ember-lit floor.

## 3. Placement rules (so it stays a game)

- Buildings stand on a street grid aligned with the region's road; a **city density** map says where (dense districts,
  thinner toward landmarks, none in the ash sea or the crater).
- **Never on the road** (a clear corridor either side), never within 25 m of a shrine, nest, gate, keepsake, memory or
  Soren scene, so the authored content is not buried and Lurkers do not spawn inside walls.
- The **wayfinding still wins**: the road, the gold lamps and the pillar of light over each gate (WORLDS.md §0.4) must still
  read through the skyline. Checked with the eye-height survey after the pass.

## 4. Chaos (Ashen Rise)

A world actor, `ADBDCatastrophe`, configured per region:

- **Falling debris:** every 6–14 s a burning block falls from the sky and strikes 25–90 m from Auren (never on him): a
  streak, an impact flash, a dust ring, a deep thud (new `Impact` sound), a little camera shake when close. A few stay
  as smoking debris.
- **Distant collapses:** now and then a rumble and a flash on the horizon.
- **Embers in the air:** the drifting particles in Ashen Rise burn orange.

The Cathedral gets none of this: its chaos is still, and silent.

## 5. Budget

The regions stream in 128 m chunks around Auren. A city is many boxes, so: bays of 4 m, about six boxes per facade per floor,
no more than a few dozen buildings per chunk in the densest districts. Measure fps before and after (it is 200+ at
1280x720 now); keep it above 120.

## 6. Steps

1. `RuinedBuilding` + rubble heaps in the builder; Ashen Rise's city (density map, street grid, exclusions).
2. Survey from eye height and from above; fps; adjust density.
3. `ADBDCatastrophe` (falling debris, distant collapses, embers) and the `Impact` sound.
4. The Cathedral's shattered, frozen precinct.
5. Survey and fps again; README / GDD / WORLDS updated.

## 7. As built (2026-10-03)

- `FDBDMeshBuilder::RuinedBuilding(FDBDRuinSpec)` and `RubbleHeap` (World/DBDMeshBuilder_Ruins.cpp). `FDBDRegionDef::NearAuthored`
  keeps generated ruins off everything authored.
- **Ashen Rise:** `FAshenRise::City` / `CityDensity` - blocks on a 46 m grid, 2-12 floors, towers of 14-24 in the dense
  districts, about one in eight leaning, fires in a share of the windows; rubble and burning heaps in the empty lots. Open:
  the road (30 m either side), crater, ash sea, Ember Quarter, Hollow Grove, Colonnade, Aqueduct ravine, arch pass,
  escarpments; the Cinder Fields keep only stumps.
- **`ADBDCatastrophe`** (Ashen Rise, `FDBDRegionDef::bCatastrophe`): a burning block every 6-14 s, 25-90 m away within 70°
  of where Auren looks, with a burning tail, an impact flash, chips and the `Impact` sound; it lies there 30 s (8 at most).
  A distant collapse every 25-55 s: `Rumble` and the horizon's glow flares. Nothing while a scene has the camera.
  Harness verbs `debris` and `collapse`.
- **Cathedral:** `FCathedral::ShatteredPrecinct` - houses on a 52 m grid in the open courts, 3-9 tall storeys, three in four
  frozen mid-collapse (`Frozen`); the processional line (east gate - plaza - nave - choir - west gate) and every named place
  stay open.
- Measured: 250-290 fps at 1280x720 in both regions (unchanged). The eye-height survey still shows the ember glow and the
  pillar of light over the skyline.
- **Smoke:** `M_DBD_Smoke` (translucent, soft-edged, drifting; `Tools/world/make_materials.py`, `DBD_MAT_ONLY=smoke`), the
  `DBDSection::Smoke` mesh section and `FDBDMeshBuilder::SmokeColumn`; about half the burning buildings send up a plume
  50-110 m tall, lit by the fire at its foot. A column belongs to the chunk holding its base (translucency must not double).
- **Felt as well as seen:** a block landing within 95 m jolts the view (`UDBDImpactShake`, a camera modifier: about 1-2
  degrees, settled in under a second, never moving the aim). The harness `log` verb now prints the view rotation.
