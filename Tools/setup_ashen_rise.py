"""
Dawn Beyond Death — Ashen Rise Greybox (v2)
Run from UE5: Edit > Execute Python Script > select this file

WHAT THIS SCRIPT DOES
  1. Clears all non-essential actors from the current level.
  2. Rebuilds Ashen Rise as a complete greybox hitting every story beat.

STORY BEAT COVERAGE (STORY.md Act One / GDD §6 Ashen Rise)
  Scene 1  The Resurrection  → Zone 1: Crater + PlayerStart + SanctuaryVolume
  Scene 2  First Steps       → Zone 2: Corridor + Echo walk-by trigger + flanking Lurkers
  Scene 3  Soren Watches     → Zone 6: Elevated ridge (east) + Trigger_SorenWatches
  Scene 4  First Death       → Zone 3: Combat arena (4 Lurkers) + SealedPassage_Block
                                        + GraceEvent_SealedPassage (DeathCount >= 1)
  Scene 5  Grace Event       → Zone 7: Archway blocked by debris
                                        + GraceEvent_DebrisArch (PlayerProximity)
  Scene 6  Exit Ashen Rise   → Zone 8: Exit corridor + Trigger_ExitToVeilwood

GDD COMPLIANCE
  - Lurkers ONLY in Ashen Rise — Corrupts debut in Veilwood (GDD §6)
  - SanctuaryVolume at spawn (safe opening zone — no light drain)
  - Two authored Grace events (GDD §7.3: at least one per region, both placed here)
  - ExponentialHeightFog tuned for ash-heavy dark atmosphere (GDD §13.2)
  - DirectionalLight near-zero: world is lit by Auren's glow, not the sky (GDD §12.2)

COORDINATE SYSTEM
  (0,  0, 0)  Resurrection Crater — Auren wakes here
  Y+          North toward Exit / Veilwood
  X+          East  (Soren's ridge is east of the main path)
  X-          West  (Echo alcove is west)
  Z+          Up
  All units = centimetres (UE default)

LEVEL LAYOUT (south to north, Y axis)
  Y ~    0   Zone 1  Resurrection Crater
  Y ~  900   Zone 2  First Steps Corridor
  Y ~ 1700   Zone 3  First Combat Arena  ← high first-death probability
  Y ~ 2500   Zone 4  Echo Memory Alcove  ← reached after sealed passage opens
  Y ~ 3200   Zone 5  Central Ruins Hub
  Y ~ 3700   Zone 6  Soren Ridge (east, elevated +500 Z)
  Y ~ 4200   Zone 7  Grace Event Debris Arch
  Y ~ 4900   Zone 8  Exit Corridor

MANUAL STEPS AFTER RUNNING
  1. World Settings > Game Mode Override: BP_DBDGameMode
  2. Build > Build Paths  (rebuild NavMesh; press P to verify green coverage)
  3. Blueprint-wire all Trigger_* actors — see Output Log for each wiring note
  4. Blueprint-wire GraceEvent_SealedPassage.OnGraceEventFired
       → Hide SealedPassage_Block, spawn volumetric light above passage
  5. Blueprint-wire GraceEvent_DebrisArch.OnGraceEventFired
       → Hide GraceDebris_Block_*, spawn volumetric light above arch lintel
  6. Replace Shrine_AshenRise_1 placeholder cube with shrine interactable Blueprint
  7. Verify SanctuaryVolume_ResurrectionCrater bounds cover PlayerStart
"""

import unreal

eal = unreal.EditorLevelLibrary

# ─────────────────────────────────────────────────────────────────────────────
# Primitive helpers
# ─────────────────────────────────────────────────────────────────────────────

PLANE = "/Engine/BasicShapes/Plane"
CUBE  = "/Engine/BasicShapes/Cube"

def v(x, y, z=0.0):
    return unreal.Vector(x, y, z)

def rot(pitch, yaw, roll):
    return unreal.Rotator(pitch, yaw, roll)

def gz(scale_z, embed=0.0):
    """
    Z center position that places a cube's bottom face at Z=0.
    embed=0.1 sinks the bottom 10% into the ground (ruined / partially buried look).
    Formula: half_height * (1 - 2*embed)
    """
    return scale_z * 50.0 * (1.0 - 2.0 * embed)

def _spawn_mesh(mesh_path, loc, scale, label=None, rotation=None):
    r = rotation if rotation else unreal.Rotator(0, 0, 0)
    actor = eal.spawn_actor_from_class(unreal.StaticMeshActor, loc, r)
    if not actor:
        return None
    m = unreal.load_asset(mesh_path)
    if m:
        actor.static_mesh_component.set_static_mesh(m)
    actor.set_actor_scale3d(scale)
    if label:
        actor.set_actor_label(label)
    return actor

def cube(loc, scale, label=None, rotation=None):
    return _spawn_mesh(CUBE, loc, scale, label, rotation)

def plane(loc, scale, label=None):
    return _spawn_mesh(PLANE, loc, scale, label)

def bp(path, loc, label=None, rotation=None):
    asset = unreal.load_asset(path)
    if not asset:
        unreal.log_warning(f"[DBD] Asset not found: {path}")
        return None
    r = rotation if rotation else unreal.Rotator(0, 0, 0)
    actor = eal.spawn_actor_from_object(asset, loc, r)
    if actor and label:
        actor.set_actor_label(label)
    return actor

# ─────────────────────────────────────────────────────────────────────────────
# Level clearing
# ─────────────────────────────────────────────────────────────────────────────

def clear_level():
    """Destroy every actor in the level except WorldSettings."""
    unreal.log("[DBD] Clearing level...")
    all_actors = eal.get_all_level_actors()
    deleted = 0
    skipped = 0
    for actor in all_actors:
        if isinstance(actor, unreal.WorldSettings):
            skipped += 1
            continue
        try:
            if eal.destroy_actor(actor):
                deleted += 1
            else:
                skipped += 1
        except Exception:
            skipped += 1
    unreal.log(f"[DBD] Cleared {deleted} actors ({skipped} skipped/protected).")

# ─────────────────────────────────────────────────────────────────────────────
# Trigger and system actor helpers
# ─────────────────────────────────────────────────────────────────────────────

def _place_trigger_box(loc, scale, label, wiring_note):
    actor = eal.spawn_actor_from_class(unreal.TriggerBox, loc)
    if actor:
        actor.set_actor_scale3d(scale)
        actor.set_actor_label(label)
        unreal.log(f"[DBD] TriggerBox '{label}' placed.")
        unreal.log(f"[DBD]   WIRE: {wiring_note}")
    else:
        unreal.log_warning(f"[DBD] Failed to place TriggerBox '{label}'.")
    return actor

def _place_grace_event_actor(loc, label, condition_int, threshold, wiring_note):
    """
    Spawn AGraceEventActor (C++ class). Falls back to TriggerBox if unavailable.

    condition_int maps to EGraceTriggerCondition:
      0 = PlayerProximity      (threshold = distance in cm)
      1 = DeathCountThreshold  (threshold = death count)
      2 = TimeSinceBeginPlay   (threshold = elapsed seconds)
    """
    cnames = {0: "PlayerProximity", 1: "DeathCountThreshold", 2: "TimeSinceBeginPlay"}
    cname = cnames.get(condition_int, str(condition_int))

    actor = None
    try:
        grace_class = unreal.load_class(None, "/Script/DawnBeyondDeath.GraceEventActor")
        if grace_class:
            actor = eal.spawn_actor_from_class(grace_class, loc)
            if actor:
                actor.set_actor_label(label)
                actor.set_editor_property("trigger_condition", condition_int)
                actor.set_editor_property("trigger_threshold", float(threshold))
                unreal.log(f"[DBD] GraceEventActor '{label}' (condition={cname}, threshold={threshold}).")
    except Exception as e:
        unreal.log_warning(f"[DBD] GraceEventActor C++ unavailable ({e}). Using TriggerBox fallback.")

    if not actor:
        actor = eal.spawn_actor_from_class(unreal.TriggerBox, loc)
        if actor:
            actor.set_actor_scale3d(v(4, 4, 4))
            actor.set_actor_label(label)
            unreal.log(f"[DBD] '{label}' placed as TriggerBox fallback.")
            unreal.log(f"[DBD]   Replace with AGraceEventActor: condition={cname}, threshold={threshold}")

    if actor:
        unreal.log(f"[DBD]   WIRE: {wiring_note}")
    return actor

def _place_sanctuary_volume(loc, scale, label):
    """
    Spawn ASanctuaryVolume (C++ class). Falls back to TriggerBox if unavailable.
    """
    actor = None
    try:
        sc_class = unreal.load_class(None, "/Script/DawnBeyondDeath.SanctuaryVolume")
        if sc_class:
            actor = eal.spawn_actor_from_class(sc_class, loc)
            if actor:
                actor.set_actor_scale3d(scale)
                actor.set_actor_label(label)
                unreal.log(f"[DBD] SanctuaryVolume '{label}' placed.")
    except Exception as e:
        unreal.log_warning(f"[DBD] SanctuaryVolume C++ unavailable ({e}). Using TriggerBox fallback.")

    if not actor:
        actor = eal.spawn_actor_from_class(unreal.TriggerBox, loc)
        if actor:
            actor.set_actor_scale3d(scale)
            actor.set_actor_label(label)
            unreal.log(f"[DBD] '{label}' placed as TriggerBox fallback. Replace with ASanctuaryVolume.")
    return actor

# ─────────────────────────────────────────────────────────────────────────────
# Zone 1 — Resurrection Crater
# Scene 1: The Resurrection
# ─────────────────────────────────────────────────────────────────────────────
# Auren wakes here. Circular ring of grand fallen columns. Dark sky, ash everywhere.
# PlayerStart at the centre. SanctuaryVolume covers the crater — no light drain
# during the opening onboarding moment (per SanctuaryVolume design intent).

def place_resurrection_crater():
    unreal.log("[DBD] Zone 1: Resurrection Crater (Scene 1)...")

    plane(v(0, 0, 0), v(55, 55, 1), "Crater_Ground")

    # Standing pillars — circular ring, radius ~420 units.
    # Varying heights: some broken short, some tall and mostly intact.
    pillars = [
        (v( 420,    0), v(1.2, 1.2, 7.0)),  # east — tall
        (v( 297,  297), v(1.2, 1.2, 4.5)),  # NE
        (v(   0,  420), v(1.2, 1.2, 8.5)),  # north — tallest
        (v(-297,  297), v(1.2, 1.2, 5.0)),  # NW
        (v(-420,    0), v(1.2, 1.2, 6.5)),  # west
        (v(-297, -297), v(1.2, 1.2, 3.5)),  # SW — broken short
        (v(   0, -420), v(1.2, 1.2, 5.5)),  # south
        (v( 297, -297), v(1.2, 1.2, 4.0)),  # SE
    ]
    for i, (xy, sc) in enumerate(pillars):
        cube(v(xy.x, xy.y, gz(sc.z, 0.05)), sc, f"Crater_Pillar_{i+1:02d}")

    # Fallen columns — horizontal slabs at slight yaw angles
    cube(v( 380, 180, gz(0.8)), v(5.0, 0.9, 0.8), "Crater_FallenCol_1", rot(0, 30, 0))
    cube(v(-250,  -80, gz(0.8)), v(4.5, 0.9, 0.8), "Crater_FallenCol_2", rot(0, -50, 0))
    cube(v(  60,  380, gz(0.7)), v(3.5, 0.9, 0.7), "Crater_FallenCol_3", rot(0, 10, 0))

    # Rubble scattered around the crater interior
    for i, (loc, sc) in enumerate([
        (v( 160,  110, gz(0.5)), v(1.8, 1.2, 0.5)),
        (v(-210,   60, gz(0.4)), v(1.2, 1.8, 0.4)),
        (v(  90, -170, gz(0.6)), v(1.5, 1.0, 0.6)),
        (v(-100,  320, gz(0.5)), v(2.2, 1.0, 0.5)),
        (v( 250, -200, gz(0.4)), v(1.0, 2.0, 0.4)),
    ]):
        cube(loc, sc, f"Crater_Rubble_{i+1:02d}")

    # PlayerStart
    ps = eal.spawn_actor_from_class(unreal.PlayerStart, v(0, 0, 120))
    if ps:
        ps.set_actor_label("PlayerStart_AshenRise")
        unreal.log("[DBD]   PlayerStart placed at (0, 0, 120).")

    # SanctuaryVolume — safe opening zone; no light drain while Auren is here
    _place_sanctuary_volume(v(0, 0, 200), v(10, 10, 4), "Sanctuary_ResurrectionCrater")

# ─────────────────────────────────────────────────────────────────────────────
# Zone 2 — First Steps Corridor
# Scene 2: First Steps
# ─────────────────────────────────────────────────────────────────────────────
# Player takes control. Light drains slowly. Two Lurkers are visible at the
# perimeter — they teach the Light system through behavior, not text.
# An Echo BoxTrigger fires the first Echo walk-by: past Auren moves north and fades.

def place_first_steps():
    unreal.log("[DBD] Zone 2: First Steps Corridor (Scene 2)...")

    plane(v(0, 900, 0), v(22, 18, 1), "FirstSteps_Ground")

    # Ruined corridor walls
    cube(v( 650, 900, gz(4.5)), v(1.0, 18, 4.5), "FirstSteps_Wall_E")
    cube(v(-650, 900, gz(4.0)), v(1.0, 18, 4.0), "FirstSteps_Wall_W")

    # Broken wall sections — partial collapses for visual interest
    cube(v( 540, 700,  gz(2.5)), v(3.5, 1.0, 2.5), "FirstSteps_Ruin_SE")
    cube(v(-480, 1050, gz(2.0)), v(3.0, 1.0, 2.0), "FirstSteps_Ruin_NW")

    # Stones on the path — atmospheric, not blocking movement
    cube(v( 220, 950,  gz(0.5)), v(2.0, 1.5, 0.5), "FirstSteps_Stone_1")
    cube(v(-300, 1100, gz(0.4)), v(1.5, 2.0, 0.4), "FirstSteps_Stone_2")
    cube(v(  80,  820, gz(0.6)), v(1.2, 0.8, 0.6), "FirstSteps_Stone_3")

    # Echo walk-by trigger (Scene 2)
    _place_trigger_box(
        v(0, 1100, 100), v(5, 3, 3),
        "Trigger_EchoWalkBy",
        "Scene 2: Spawn BP_EchoActor at (0, 800, 100) facing north. Echo walks to "
        "(0, 1300, 100) then fades. No interaction. Teaches: Auren has been here before. "
        "Fires once on BeginOverlap."
    )

# ─────────────────────────────────────────────────────────────────────────────
# Zone 3 — First Combat Arena
# Scene 4: First Death (GDD: high death probability, death reveals truth)
# ─────────────────────────────────────────────────────────────────────────────
# Open courtyard. 4 Lurkers circle just outside Auren's light radius.
# North wall has a sealed centre gap (SealedPassage_Block). After Auren dies once,
# GraceEvent_SealedPassage fires and hides the block — path opens unearned.

def place_combat_arena():
    unreal.log("[DBD] Zone 3: First Combat Arena (Scene 4)...")

    plane(v(0, 1700, 0), v(35, 25, 1), "Combat_Ground")

    # Arena walls — broken perimeter, partial enclosure
    cube(v( 750, 1700, gz(3.5)), v(1.0, 10, 3.5), "Combat_Wall_E")
    cube(v(-750, 1700, gz(3.0)), v(1.0, 10, 3.0), "Combat_Wall_W")
    cube(v(0, 1300, gz(2.5)), v(12, 1.0, 2.5), "Combat_Wall_S")

    # North wall: two partial sections with a gap in the centre
    cube(v(-450, 2100, gz(3.2)), v(5.5, 1.0, 3.2), "Combat_Wall_N_Left")
    cube(v( 450, 2100, gz(3.2)), v(5.5, 1.0, 3.2), "Combat_Wall_N_Right")

    # Sealed passage — fills the gap. GraceEvent hides this after first death.
    cube(v(0, 2100, gz(3.2)), v(4.5, 1.0, 3.2), "SealedPassage_Block")
    unreal.log("[DBD]   SealedPassage_Block placed. Wire GraceEvent_SealedPassage to hide it on fire.")

    # Cover rubble inside the arena — breaks Lurker line of sight, creates tension
    for i, (loc, sc) in enumerate([
        (v( 500, 1450, gz(0.9)), v(3.0, 1.8, 0.9)),
        (v(-420, 1600, gz(0.8)), v(2.0, 2.5, 0.8)),
        (v( 280, 1900, gz(1.0)), v(1.8, 1.5, 1.0)),
        (v(-180, 1400, gz(0.7)), v(2.5, 2.0, 0.7)),
        (v(  60, 1750, gz(0.6)), v(1.5, 1.2, 0.6)),
    ]):
        cube(loc, sc, f"Combat_Rubble_{i+1:02d}")

    # Grace Event — sealed passage opens on first death (Scene 4)
    _place_grace_event_actor(
        v(0, 2050, 100),
        "GraceEvent_SealedPassage",
        condition_int=1,   # DeathCountThreshold
        threshold=1.0,
        wiring_note="Scene 4 (First Death / Grace Interrupts Systems): On OnGraceEventFired — "
                    "hide SealedPassage_Block; play volumetric light from above the passage "
                    "(warm, wider than Auren's glow, from Z above wall); play restrained "
                    "harmonic audio motif. Path opens unearned. Fires once."
    )

# ─────────────────────────────────────────────────────────────────────────────
# Zone 4 — Echo Memory Alcove
# Scene 2 (echo memory location) + Repentance Shrine
# ─────────────────────────────────────────────────────────────────────────────
# Stone alcove to the west of the forward path. Reached after the sealed passage
# opens. A second Echo trigger fires here: an authored pre-game memory of Auren
# pausing at a stone (not from the current run — already happened).
# A shrine placeholder teaches the light-restore mechanic.

def place_echo_alcove():
    unreal.log("[DBD] Zone 4: Echo Memory Alcove...")

    plane(v(-850, 2500, 0), v(20, 18, 1), "EchoAlcove_Ground")

    # Stone enclosure — feels like a deliberate, purposeful place
    cube(v(-1400, 2500, gz(4.5)), v(1.0, 16, 4.5), "EchoAlcove_Wall_Back")
    cube(v(-850,  2250, gz(3.0)), v(10, 1.0, 3.0), "EchoAlcove_Wall_S")
    cube(v(-850,  2750, gz(3.0)), v(10, 1.0, 3.0), "EchoAlcove_Wall_N")

    # Partial fallen roof slab overhead — shelter quality
    cube(v(-1100, 2500, gz(1.0) + 350), v(6.5, 14, 1.0), "EchoAlcove_FallenRoof")

    # The stone where the Echo pauses (bench-like, purposeful placement)
    cube(v(-1100, 2500, gz(0.8)), v(2.5, 1.0, 0.8), "EchoAlcove_MemoryStone")
    cube(v(-950,  2600, gz(0.5)), v(1.5, 1.8, 0.5), "EchoAlcove_Stone_2")

    # Echo memory trigger
    _place_trigger_box(
        v(-1050, 2500, 100), v(6, 5, 3),
        "Trigger_EchoMemory_Alcove",
        "Scene 2: Spawn authored pre-game Echo. Past Auren enters alcove, pauses at "
        "EchoAlcove_MemoryStone for ~3s, then fades. This is a pre-game memory "
        "(not current-run data). Fires once on BeginOverlap."
    )

    # Repentance Shrine placeholder — cube standing upright in the alcove.
    # Replace with shrine interactable Blueprint that broadcasts to RepentanceComponent.
    cube(v(-1150, 2400, gz(2.5)), v(1.2, 1.2, 2.5), "Shrine_AshenRise_1")
    unreal.log("[DBD]   Shrine_AshenRise_1 = placeholder cube. Replace with shrine interactable.")

# ─────────────────────────────────────────────────────────────────────────────
# Zone 5 — Central Ruins Hub
# ─────────────────────────────────────────────────────────────────────────────
# Grand ruined hall. Converges paths from the east and west.
# Architecture suggests this was once an important structure — tall walls,
# interior colonnade, fallen roof sections.

def place_central_hub():
    unreal.log("[DBD] Zone 5: Central Ruins Hub...")

    plane(v(0, 3200, 0), v(55, 40, 1), "Hub_Ground")

    # Exterior walls — tall remnants
    cube(v( 900, 3200, gz(8.0)), v(1.0, 20, 8.0), "Hub_Wall_E")
    cube(v(-900, 3200, gz(7.0)), v(1.0, 16, 7.0), "Hub_Wall_W")
    cube(v(0, 2900, gz(5.5)), v(18, 1.0, 5.5), "Hub_Wall_S")
    # North is open — path continues forward

    # Interior colonnade — four grand pillars, slightly embedded for ruined look
    for loc, sc, label in [
        (v( 450, 3000, 0), v(1.8, 1.8, 9.0), "Hub_Col_NE"),
        (v(-450, 3000, 0), v(1.8, 1.8, 9.0), "Hub_Col_NW"),
        (v( 450, 3400, 0), v(1.8, 1.8, 8.0), "Hub_Col_SE"),
        (v(-450, 3400, 0), v(1.8, 1.8, 7.5), "Hub_Col_SW"),
    ]:
        cube(v(loc.x, loc.y, gz(sc.z, 0.08)), sc, label)

    # Fallen roof sections — large slabs at slight angles
    cube(v( 250, 3100, gz(1.2) + 80),  v(6.5, 2.5, 1.2), "Hub_FallenRoof_1", rot(0, 18, 12))
    cube(v(-350, 3350, gz(1.0) + 60),  v(5.0, 3.5, 1.0), "Hub_FallenRoof_2", rot(0, -12, 20))
    cube(v( 100, 3500, gz(1.4) + 100), v(7.5, 1.8, 1.4), "Hub_FallenRoof_3", rot(0, 5, -15))

    # Ground rubble
    for i, (loc, sc) in enumerate([
        (v( 600, 3200, gz(1.1)), v(3.5, 2.5, 1.1)),
        (v(-550, 3100, gz(0.9)), v(2.5, 3.5, 0.9)),
        (v( 150, 3500, gz(1.3)), v(3.0, 2.0, 1.3)),
        (v(-200, 2950, gz(0.8)), v(2.0, 1.5, 0.8)),
    ]):
        cube(loc, sc, f"Hub_Rubble_{i+1:02d}")

# ─────────────────────────────────────────────────────────────────────────────
# Zone 6 — Soren Ridge
# Scene 3: Soren Watches
# ─────────────────────────────────────────────────────────────────────────────
# Elevated platform to the EAST of the main path. Soren stands here and watches.
# The ridge is visible from the path but not traversable — a collapsed structure
# blocks direct approach. When Auren rounds the structure the cutscene trigger fires:
# camera cuts to Soren's silhouette on the ridge; he turns and walks into darkness.

def place_soren_ridge():
    unreal.log("[DBD] Zone 6: Soren Ridge (Scene 3)...")

    # Ridge base — elevated +500 units above ground level
    ridge_base_z = 500.0
    platform_sz  = 4.0
    platform_top = ridge_base_z + platform_sz * 100

    cube(v(1300, 3700, ridge_base_z + gz(platform_sz)), v(22, 8, platform_sz), "Ridge_Platform")
    cube(v(1300, 3700, platform_top + gz(0.8)),          v(20, 0.8, 0.8), "Ridge_EdgeFront")

    # Soren's stone — where he stands when watching
    cube(v(1200, 3800, platform_top + gz(1.0)), v(3.0, 2.5, 1.0), "Ridge_SorenStone")

    # Ruined battlements along the ridge edge
    for i, x in enumerate(range(800, 1800, 280)):
        cube(v(x, 3950, platform_top + gz(2.0)), v(1.2, 1.0, 2.0), f"Ridge_Battlement_{i+1:02d}")

    # East wall blocking direct climb — ridge is seen, not visited
    cube(v(850, 3700, gz(9.0)), v(3.5, 8, 9.0), "Ridge_EastWall")

    # Collapsed structure Auren rounds (what hides the ridge until the cutscene cut)
    cube(v(400, 3550, gz(5.5)), v(1.0, 7, 5.5), "Ridge_CollapseWall_1")
    cube(v(400, 3650, gz(4.0)), v(7, 1.0, 4.0), "Ridge_CollapseWall_2")
    cube(v(300, 3580, gz(0.9)), v(5, 1.8, 0.9), "Ridge_CollapseFallen")

    # Scene 3 cutscene trigger
    _place_trigger_box(
        v(400, 3650, 100), v(7, 6, 4),
        "Trigger_SorenWatches",
        "Scene 3 (Soren Watches): Cut camera to Ridge_SorenStone — Soren silhouetted "
        "(dark Angelic outline, no detail). All Lurkers in range freeze while he is visible. "
        "Soren turns and walks north into darkness. Camera returns to player. "
        "No dialogue, no music change. Fires once."
    )

# ─────────────────────────────────────────────────────────────────────────────
# Zone 7 — Grace Event Debris Arch
# Scene 5: Grace Event: Ashen Rise
# ─────────────────────────────────────────────────────────────────────────────
# A grand arch frames a passage north. Debris BLOCKS the arch completely.
# When Auren approaches (PlayerProximity), GraceEvent_DebrisArch fires:
#   — volumetric light descends from above (warm, wide, not Auren's glow)
#   — GraceDebris_Block_* actors are hidden, path clears
#   — restrained harmonic audio tone, brief
#   — no UI notification (GDD §7.3: Grace is quiet)
# GDD §7.3 example: "Ashen Rise: a sealed passage opens for no reason."

def place_grace_debris():
    unreal.log("[DBD] Zone 7: Grace Event Debris Arch (Scene 5)...")

    plane(v(0, 4200, 0), v(30, 22, 1), "GraceDebris_Ground")

    # Corridor walls leading to the arch
    cube(v( 650, 4200, gz(4.5)), v(1.0, 14, 4.5), "GraceDebris_Wall_E")
    cube(v(-650, 4200, gz(4.0)), v(1.0, 12, 4.0), "GraceDebris_Wall_W")

    # The arch — still standing, implies the world remembers grandeur
    arch_pillar_sz = 8.0
    arch_top = arch_pillar_sz * 100  # top of pillars at z=800
    lintel_sz = 1.2
    cube(v(-280, 4050, gz(arch_pillar_sz)), v(1.2, 1.2, arch_pillar_sz), "GraceDebris_Arch_L")
    cube(v( 280, 4050, gz(arch_pillar_sz)), v(1.2, 1.2, arch_pillar_sz), "GraceDebris_Arch_R")
    cube(v(0,    4050, arch_top + gz(lintel_sz)), v(6.5, 1.5, lintel_sz), "GraceDebris_Arch_Lintel")

    # Debris filling the arch passage — hidden by GraceEvent on fire
    cube(v(  0, 4050, gz(3.0)),        v(5.0, 1.8, 3.0), "GraceDebris_Block_Main")
    cube(v(-170, 4050, gz(2.5) + 150), v(2.2, 1.8, 2.5), "GraceDebris_Block_L")
    cube(v( 170, 4050, gz(2.0) + 100), v(2.8, 2.2, 2.0), "GraceDebris_Block_R")
    cube(v(   0, 4050, gz(1.0) + 360), v(4.0, 1.8, 1.0), "GraceDebris_Block_Top")
    unreal.log("[DBD]   GraceDebris_Block_* actors placed. GraceEvent hides these on fire.")

    # Grace Event — proximity triggers the unearned path-clearing (Scene 5)
    _place_grace_event_actor(
        v(0, 3790, 100),
        "GraceEvent_DebrisArch",
        condition_int=0,   # PlayerProximity
        threshold=600.0,   # fires when Auren is within 600 cm
        wiring_note="Scene 5 (Grace Event: Ashen Rise): On OnGraceEventFired — "
                    "hide all GraceDebris_Block_* actors; spawn volumetric light from above "
                    "arch lintel (warm, wider than Auren's glow); play restrained harmonic "
                    "audio motif. No UI notification. Grace Interrupts Systems: path given, "
                    "not earned. Fires once."
    )

# ─────────────────────────────────────────────────────────────────────────────
# Zone 8 — Exit Corridor
# Scene 6: Exit Ashen Rise
# ─────────────────────────────────────────────────────────────────────────────
# Narrow corridor. No enemies. The level transition fires when Auren crosses
# the threshold — no cutscene, no marker. He simply walks through.

def place_exit():
    unreal.log("[DBD] Zone 8: Exit Corridor (Scene 6)...")

    plane(v(0, 4850, 0), v(18, 18, 1), "Exit_Ground")

    # Narrowing corridor walls — spatial compression signals transition
    cube(v( 350, 4850, gz(4.5)), v(1.0, 14, 4.5), "Exit_Wall_E")
    cube(v(-350, 4850, gz(4.0)), v(1.0, 12, 4.0), "Exit_Wall_W")

    # Threshold arch — a formal passage into the next region
    arch_sz = 6.5
    arch_top = arch_sz * 100
    lintel_sz = 1.2
    cube(v(-280, 5200, gz(arch_sz)), v(1.2, 1.2, arch_sz), "Exit_Arch_L")
    cube(v( 280, 5200, gz(arch_sz)), v(1.2, 1.2, arch_sz), "Exit_Arch_R")
    cube(v(0,    5200, arch_top + gz(lintel_sz)), v(6.5, 1.5, lintel_sz), "Exit_Arch_Lintel")

    # Level transition trigger
    _place_trigger_box(
        v(0, 5350, 100), v(5, 2, 5),
        "Trigger_ExitToVeilwood",
        "Scene 6 (Exit Ashen Rise): Load Lvl_Veilwood. No cutscene — Auren walks through. "
        "Material Parameter Collection transition: ash textures blend to dense forest growth."
    )

# ─────────────────────────────────────────────────────────────────────────────
# Boundary Walls
# ─────────────────────────────────────────────────────────────────────────────

def place_boundary_walls():
    unreal.log("[DBD] Boundary Walls...")
    level_half_y = 2700
    for loc, sc, label in [
        (v( 2600, level_half_y, gz(7.0)), v(1, 56, 7), "Boundary_E"),
        (v(-2600, level_half_y, gz(7.0)), v(1, 56, 7), "Boundary_W"),
        (v(0,  5600, gz(7.0)),            v(56, 1, 7), "Boundary_N"),
        (v(0,  -600, gz(7.0)),            v(56, 1, 7), "Boundary_S"),
    ]:
        cube(loc, sc, label)

# ─────────────────────────────────────────────────────────────────────────────
# Enemies — Lurkers ONLY
# GDD §6 Ashen Rise: "Enemy composition: Lurkers only."
# Corrupts do not appear until Veilwood (GDD §6 Veilwood).
# ─────────────────────────────────────────────────────────────────────────────
# Placement intent: Lurkers sit just outside Auren's expected light radius
# (~600–700 units from path centre). They circle and wait. The player learns
# the Light system through Lurker behavior — repelled at high light, drawn
# in at low light — without a tutorial prompt (GDD §3 Pillar 1).

def place_enemies():
    unreal.log("[DBD] Enemies (Lurkers only — Corrupts debut in Veilwood per GDD §6)...")

    placements = [
        # Zone 2 — First Steps: flanking the corridor, teaching Lurker standoff behavior
        (v( 580,  820, 100), "Lurker_FirstSteps_E"),
        (v(-580, 1050, 100), "Lurker_FirstSteps_W"),
        # Zone 3 — Combat Arena: four Lurkers at perimeter, circling just outside light radius
        (v( 620, 1500, 100), "Lurker_Combat_E"),
        (v(-620, 1500, 100), "Lurker_Combat_W"),
        (v(   0, 2000, 100), "Lurker_Combat_N"),
        (v( 300, 1300, 100), "Lurker_Combat_SE"),
        # Zone 5 — Central Hub: two Lurkers in the ruins
        (v( 700, 3100, 100), "Lurker_Hub_E"),
        (v(-700, 3050, 100), "Lurker_Hub_W"),
    ]
    for loc, label in placements:
        if bp("/Game/Characters/Lurker/BP_Lurker", loc, label):
            unreal.log(f"[DBD]   {label}")

# ─────────────────────────────────────────────────────────────────────────────
# NavMesh
# ─────────────────────────────────────────────────────────────────────────────

def place_navmesh():
    unreal.log("[DBD] NavMesh Bounds Volume...")
    try:
        nav = eal.spawn_actor_from_class(unreal.NavMeshBoundsVolume, v(0, 2700, 600))
        if nav:
            nav.set_actor_scale3d(v(60, 110, 25))
            nav.set_actor_label("NavMesh_AshenRise")
            unreal.log("[DBD]   NavMesh placed. Run Build > Build Paths to generate.")
        else:
            unreal.log_warning("[DBD]   NavMesh returned None — add manually.")
    except Exception as e:
        unreal.log_warning(f"[DBD]   NavMesh failed: {e}")

# ─────────────────────────────────────────────────────────────────────────────
# Atmosphere
# GDD §6 Ashen Rise: "Ash, ruin, collapsed structures. Sky is dark. No sun."
# GDD §13.2: "Ashen Rise: wind, settling ash, silence beneath."
# ─────────────────────────────────────────────────────────────────────────────

def place_atmosphere():
    unreal.log("[DBD] Atmosphere (dark sky, no sun, ash-heavy fog)...")

    try:
        eal.spawn_actor_from_class(unreal.SkyAtmosphere, v(0, 0, 0))
        unreal.log("[DBD]   SkyAtmosphere placed.")
    except Exception as e:
        unreal.log_warning(f"[DBD]   SkyAtmosphere: {e}")

    try:
        fog = eal.spawn_actor_from_class(unreal.ExponentialHeightFog, v(0, 0, 200))
        if fog:
            fog.set_actor_label("AshenRise_Fog")
            comp = fog.get_component_by_class(unreal.ExponentialHeightFogComponent)
            if comp:
                comp.set_editor_property("fog_density", 0.05)
                comp.set_editor_property("fog_max_opacity", 0.82)
                comp.set_editor_property(
                    "fog_inscattering_color",
                    unreal.LinearColor(0.12, 0.10, 0.10, 1.0)  # warm dark ash tint
                )
        unreal.log("[DBD]   ExponentialHeightFog placed (dense ash atmosphere).")
    except Exception as e:
        unreal.log_warning(f"[DBD]   Fog: {e}")

    # Directional light — near-zero intensity. The world is lit by Auren's glow.
    try:
        dl = eal.spawn_actor_from_class(unreal.DirectionalLight, v(0, 0, 1000))
        if dl:
            dl.set_actor_label("AshenRise_DirLight")
            dl.set_actor_rotation(unreal.Rotator(-10, 0, 0))
            comp = dl.get_component_by_class(unreal.DirectionalLightComponent)
            if comp:
                comp.set_editor_property("intensity", 0.05)
                comp.set_editor_property(
                    "light_color",
                    unreal.LinearColor(0.18, 0.16, 0.22, 1.0)  # cold deep violet
                )
        unreal.log("[DBD]   DirectionalLight placed (near-zero — no sun).")
    except Exception as e:
        unreal.log_warning(f"[DBD]   DirectionalLight: {e}")

    # Sky Light — low ambient from the gloomy sky
    try:
        sky = eal.spawn_actor_from_class(unreal.SkyLight, v(0, 0, 0))
        if sky:
            sky.set_actor_label("AshenRise_SkyLight")
            comp = sky.get_component_by_class(unreal.SkyLightComponent)
            if comp:
                comp.set_editor_property("intensity", 0.15)
        unreal.log("[DBD]   SkyLight placed (low ambient).")
    except Exception as e:
        unreal.log_warning(f"[DBD]   SkyLight: {e}")

# ─────────────────────────────────────────────────────────────────────────────
# Main
# ─────────────────────────────────────────────────────────────────────────────

def main():
    unreal.log("[DBD] ══════════════════════════════════════════")
    unreal.log("[DBD]  Ashen Rise Greybox v2 — BUILD START")
    unreal.log("[DBD] ══════════════════════════════════════════")
    unreal.log("[DBD] Scenes: 1 Resurrection → 2 First Steps → 3 Soren Watches →")
    unreal.log("[DBD]         4 First Death → 5 Grace Event → 6 Exit Ashen Rise")
    unreal.log("[DBD] Enemies: Lurkers only (GDD §6)")

    steps = [
        ("Clearing Level",              clear_level),
        ("Zone 1: Resurrection Crater", place_resurrection_crater),
        ("Zone 2: First Steps",         place_first_steps),
        ("Zone 3: Combat Arena",        place_combat_arena),
        ("Zone 4: Echo Alcove",         place_echo_alcove),
        ("Zone 5: Central Ruins Hub",   place_central_hub),
        ("Zone 6: Soren Ridge",         place_soren_ridge),
        ("Zone 7: Grace Debris Arch",   place_grace_debris),
        ("Zone 8: Exit Corridor",       place_exit),
        ("Boundary Walls",              place_boundary_walls),
        ("Enemies",                     place_enemies),
        ("NavMesh",                     place_navmesh),
        ("Atmosphere",                  place_atmosphere),
    ]

    with unreal.ScopedSlowTask(len(steps), "Building Ashen Rise...") as task:
        task.make_dialog(True)
        for label, fn in steps:
            task.enter_progress_frame(1, label)
            fn()

    eal.save_current_level()

    unreal.log("")
    unreal.log("[DBD] ══════════════════════════════════════════")
    unreal.log("[DBD]  BUILD COMPLETE")
    unreal.log("[DBD] ══════════════════════════════════════════")
    unreal.log("")
    unreal.log("[DBD] REQUIRED MANUAL STEPS:")
    unreal.log("[DBD]   1. World Settings > Game Mode Override: BP_DBDGameMode")
    unreal.log("[DBD]   2. Build > Build Paths  (NavMesh; press P to verify green coverage)")
    unreal.log("[DBD]   3. Wire Trigger_EchoWalkBy        (see Output Log above)")
    unreal.log("[DBD]   4. Wire Trigger_EchoMemory_Alcove (see Output Log above)")
    unreal.log("[DBD]   5. Wire Trigger_SorenWatches      (see Output Log above)")
    unreal.log("[DBD]   6. Wire GraceEvent_SealedPassage.OnGraceEventFired")
    unreal.log("[DBD]      → Hide SealedPassage_Block, spawn volumetric light above passage")
    unreal.log("[DBD]   7. Wire GraceEvent_DebrisArch.OnGraceEventFired")
    unreal.log("[DBD]      → Hide GraceDebris_Block_*, spawn volumetric light above arch lintel")
    unreal.log("[DBD]   8. Wire Trigger_ExitToVeilwood    (see Output Log above)")
    unreal.log("[DBD]   9. Replace Shrine_AshenRise_1 cube with shrine interactable Blueprint")
    unreal.log("[DBD]  10. Verify Sanctuary_ResurrectionCrater bounds cover PlayerStart area")
    unreal.log("")
    unreal.log("[DBD] STORY BEAT CHECKLIST:")
    unreal.log("[DBD]   [✓] Scene 1  Resurrection Crater + PlayerStart + SanctuaryVolume")
    unreal.log("[DBD]   [✓] Scene 2  First Steps Corridor + Trigger_EchoWalkBy + Trigger_EchoMemory_Alcove")
    unreal.log("[DBD]   [✓] Scene 3  Soren Ridge (east, elevated) + Trigger_SorenWatches")
    unreal.log("[DBD]   [✓] Scene 4  Combat Arena + SealedPassage_Block + GraceEvent_SealedPassage")
    unreal.log("[DBD]   [✓] Scene 5  Grace Debris Arch + GraceEvent_DebrisArch + GraceDebris_Block_*")
    unreal.log("[DBD]   [✓] Scene 6  Exit Corridor + Trigger_ExitToVeilwood")
    unreal.log("[DBD]   [✓] Lurkers only — no Corrupt (GDD §6: Corrupts debut in Veilwood)")


main()
