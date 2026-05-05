"""
Dawn Beyond Death — Ashen Rise Block-out
Run from UE5: Edit > Execute Python Script > select this file

Layout matches the Ashen Rise level sketch:
  (0, 0)      = Resurrection Crater (Auren spawns here)
  (0, 4500)   = Ridge (Soren watches from here)
  Y+ = North toward Ridge / Exit to Veilwood
  Y- = South toward level entry (not used)

Key locations placed:
  - Resurrection Crater (circular ruin ring)
  - First Combat Area  (Lurkers circle here)
  - Echo Spawn Area    (left of combat area)
  - Central Ruins Hub  (mid-level structure)
  - Collapsed Archway  (upper-left)
  - Broken Tower       (upper-right)
  - Ridge              (Soren cutscene trigger, top)
  - Ground, boundary walls, rubble
  - NavMesh volume, Sky Atmosphere, Height Fog
  - 3 Lurkers (combat area), 2 Corrupt (mid/hub)
"""

import unreal

eal = unreal.EditorLevelLibrary

# ── Helpers ───────────────────────────────────────────────────────────────────

def mesh(mesh_path, loc, scale, label=None, rot=None):
    r = rot if rot else unreal.Rotator(0, 0, 0)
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

PLANE = "/Engine/BasicShapes/Plane"
CUBE  = "/Engine/BasicShapes/Cube"

def cube(loc, scale, label=None, rot=None):
    return mesh(CUBE, loc, scale, label, rot)

def plane(loc, scale, label=None):
    return mesh(PLANE, loc, scale, label)

def bp(path, loc, label=None):
    asset = unreal.load_asset(path)
    if not asset:
        unreal.log_warning(f"[DBD] Not found: {path}")
        return None
    a = eal.spawn_actor_from_object(asset, loc, unreal.Rotator(0, 0, 0))
    if a and label:
        a.set_actor_label(label)
    return a

def v(x, y, z): return unreal.Vector(x, y, z)
def s(x, y, z): return unreal.Vector(x, y, z)

# ── Ground ────────────────────────────────────────────────────────────────────

def place_ground():
    unreal.log("[DBD] Ground...")
    plane(v(0, 2000, 0), s(120, 80, 1), "Ground_AshenRise")

# ── Resurrection Crater (Spawn) ───────────────────────────────────────────────
# Circular ring of stone at the base of the level. Auren awakens here.

def place_resurrection_crater():
    unreal.log("[DBD] Resurrection Crater...")
    ring = [
        # Stone pillars arranged in a rough circle, radius ~400 units
        (v(  400,    0, 80), s(0.8, 0.8, 4)),
        (v(  280,  280, 80), s(0.8, 0.8, 3)),
        (v(    0,  400, 80), s(0.8, 0.8, 4.5)),
        (v( -280,  280, 80), s(0.8, 0.8, 3.5)),
        (v( -400,    0, 80), s(0.8, 0.8, 4)),
        (v( -280, -280, 80), s(0.8, 0.8, 2.5)),
        (v(    0, -400, 80), s(0.8, 0.8, 3)),
        (v(  280, -280, 80), s(0.8, 0.8, 3)),
    ]
    for i, (loc, scale) in enumerate(ring):
        cube(loc, scale, f"Crater_Pillar_{i+1:02d}")

    # Rubble inside the crater
    crater_rubble = [
        (v( 150,  100, 25), s(1.5, 1.0, 0.5)),
        (v(-200,   50, 20), s(1.0, 1.5, 0.4)),
        (v(  80, -150, 30), s(1.2, 0.8, 0.6)),
    ]
    for i, (loc, scale) in enumerate(crater_rubble):
        cube(loc, scale, f"Crater_Rubble_{i+1:02d}")

# ── First Combat Area (centre of map) ─────────────────────────────────────────
# Open courtyard — Lurkers circle just beyond Auren's light radius.
# High probability of first death here (GDD: death reveals truth).

def place_combat_area():
    unreal.log("[DBD] First Combat Area...")
    # Broken low walls framing the arena
    walls = [
        (v( 600, 1500, 100), s(0.8, 6,  2.5), "Combat_Wall_E"),
        (v(-600, 1500, 100), s(0.8, 6,  2.5), "Combat_Wall_W"),
        (v(   0, 1800, 100), s(6,  0.8, 1.8), "Combat_Wall_N_Low"),
        (v(   0, 1200, 100), s(5,  0.8, 1.5), "Combat_Wall_S_Low"),
    ]
    for loc, scale, label in walls:
        cube(loc, scale, label)

    # Rubble to break line of sight
    rubble = [
        (v( 350, 1350, 35), s(2.5, 1.5, 0.9)),
        (v(-300, 1600, 30), s(1.8, 2.0, 0.7)),
        (v( 200, 1750, 40), s(1.5, 1.2, 1.0)),
    ]
    for i, (loc, scale) in enumerate(rubble):
        cube(loc, scale, f"Combat_Rubble_{i+1:02d}")

# ── Echo Spawn Area (left of combat area) ─────────────────────────────────────
# Quiet alcove. Auren's first Echo appears — past self walks the path and fades.

def place_echo_area():
    unreal.log("[DBD] Echo Spawn Area...")
    # Stone alcove walls
    walls = [
        (v(-1500, 1400, 150), s(0.8, 5, 3),   "Echo_Wall_Back"),
        (v(-1200, 1200, 120), s(4,  0.8, 2.5), "Echo_Wall_Front"),
        (v(-1800, 1500, 120), s(0.8, 4, 2.5),  "Echo_Wall_Side"),
    ]
    for loc, scale, label in walls:
        cube(loc, scale, label)

    cube(v(-1500, 1500, 40), s(1.5, 1.0, 0.6), "Echo_Stone_1")
    cube(v(-1300, 1700, 30), s(1.0, 1.5, 0.4), "Echo_Stone_2")

# ── Blocked Debris / Grace Event (upper left) ─────────────────────────────────
# Path blocked by fallen stone. Opened by Grace mid-level — not by player action.

def place_grace_event_debris():
    unreal.log("[DBD] Grace Event Debris (blocked path)...")
    # Large fallen stones blocking a narrow passage
    cube(v(-1800, 2600, 100), s(4, 1.5, 2.5), "GraceDebris_Block_1")
    cube(v(-1600, 2700, 80),  s(2.5, 2, 2.0), "GraceDebris_Block_2")
    cube(v(-2000, 2500, 60),  s(2, 2.5, 1.5), "GraceDebris_Block_3")
    # Archway above the passage
    cube(v(-1800, 2650, 250), s(5, 1.5, 0.8), "GraceDebris_Lintel")

# ── Central Ruins Hub ─────────────────────────────────────────────────────────
# Convergence point. Paths from Echo Area, Combat Area, and Blocked Debris meet.

def place_central_hub():
    unreal.log("[DBD] Central Ruins Hub...")
    hub_walls = [
        (v(   0, 2500, 200), s(0.8, 15, 4),   "Hub_Wall_E"),
        (v(-800, 2500, 180), s(0.8, 10, 3.5),  "Hub_Wall_W"),
        (v(-400, 3000, 160), s(8,  0.8, 3.2),  "Hub_Wall_N"),
        (v(-400, 2000, 150), s(6,  0.8, 3.0),  "Hub_Wall_S"),
    ]
    for loc, scale, label in hub_walls:
        cube(loc, scale, label)

    hub_rubble = [
        (v( 200, 2400, 45), s(3, 2, 1.0)),
        (v(-600, 2600, 35), s(2, 3, 0.8)),
        (v( 100, 2700, 50), s(2.5, 1.5, 1.2)),
    ]
    for i, (loc, scale) in enumerate(hub_rubble):
        cube(loc, scale, f"Hub_Rubble_{i+1:02d}")

# ── Collapsed Archway (upper left) ────────────────────────────────────────────

def place_collapsed_archway():
    unreal.log("[DBD] Collapsed Archway...")
    # Two standing pillars with a broken lintel
    cube(v(-1400, 3400, 150), s(1.2, 1.2, 6), "Arch_Pillar_L")
    cube(v(-1000, 3400, 150), s(1.2, 1.2, 6), "Arch_Pillar_R")
    cube(v(-1200, 3400, 270), s(5, 1.5, 1),   "Arch_Lintel_Broken")
    # Fallen arch piece on the ground
    cube(v(-1200, 3200, 40),  s(4, 1.2, 0.8), "Arch_Fallen_Piece")

# ── Broken Tower (upper right) ────────────────────────────────────────────────

def place_broken_tower():
    unreal.log("[DBD] Broken Tower...")
    # Tall tower, broken top
    cube(v(1500, 3500, 300), s(3, 3, 12),  "Tower_Base")
    cube(v(1500, 3500, 650), s(3.5, 3.5, 2), "Tower_TopRubble")
    # Fallen tower debris
    cube(v(1200, 3300, 50),  s(4, 1.5, 1.0), "Tower_Debris_1")
    cube(v(1700, 3200, 40),  s(2.5, 2.5, 0.8), "Tower_Debris_2")
    cube(v(1400, 3700, 60),  s(3, 1.2, 1.2), "Tower_Debris_3")

# ── Ridge (Soren Watches) ─────────────────────────────────────────────────────
# Elevated area at the top of the level. Soren stands here silently.
# Cutscene trigger fires when Auren reaches the ridge approach.

def place_ridge():
    unreal.log("[DBD] Ridge (Soren watches)...")
    # Elevated stone ridge
    cube(v(0, 4500, 0),    s(25, 5, 3),   "Ridge_Platform")
    cube(v(0, 4500, 200),  s(20, 0.5, 1), "Ridge_Edge")
    # Soren's vantage stone (where he stands)
    cube(v(0, 4600, 280),  s(2, 2, 1),    "Ridge_SorenStone")
    # Ridge walls — ruined battlements
    for i, x in enumerate(range(-1000, 1100, 400)):
        cube(v(x, 4700, 300), s(0.8, 0.8, 2.5), f"Ridge_Battlement_{i+1:02d}")

# ── Boundary Walls ────────────────────────────────────────────────────────────

def place_boundary_walls():
    unreal.log("[DBD] Boundary walls...")
    boundary = [
        (v( 2800, 2000, 200), s(1, 60, 5), "Boundary_E"),
        (v(-2800, 2000, 200), s(1, 60, 5), "Boundary_W"),
        (v(    0, 5000, 200), s(60, 1, 5), "Boundary_N"),
        (v(    0,-1000, 200), s(60, 1, 5), "Boundary_S"),
    ]
    for loc, scale, label in boundary:
        cube(loc, scale, label)

# ── NavMesh Volume ────────────────────────────────────────────────────────────

def place_navmesh():
    unreal.log("[DBD] NavMesh Bounds Volume...")
    try:
        nav = eal.spawn_actor_from_class(
            unreal.NavMeshBoundsVolume,
            v(0, 2000, 500)
        )
        if nav:
            nav.set_actor_scale3d(s(65, 75, 20))
            nav.set_actor_label("NavMesh_AshenRise")
            unreal.log("[DBD] NavMesh placed.")
        else:
            unreal.log_warning("[DBD] NavMesh returned None — add manually.")
    except Exception as e:
        unreal.log_warning(f"[DBD] NavMesh failed: {e}")

# ── Atmosphere ────────────────────────────────────────────────────────────────

def place_atmosphere():
    unreal.log("[DBD] Atmosphere...")
    try:
        eal.spawn_actor_from_class(unreal.SkyAtmosphere, v(0, 0, 0))
        unreal.log("[DBD] SkyAtmosphere placed.")
    except Exception as e:
        unreal.log_warning(f"[DBD] SkyAtmosphere: {e}")

    try:
        fog = eal.spawn_actor_from_class(unreal.ExponentialHeightFog, v(0, 0, 200))
        if fog:
            fog.set_actor_label("AshenRise_Fog")
            comp = fog.get_component_by_class(unreal.ExponentialHeightFogComponent)
            if comp:
                comp.set_editor_property("fog_density", 0.04)
                comp.set_editor_property("fog_max_opacity", 0.80)
        unreal.log("[DBD] Height Fog placed.")
    except Exception as e:
        unreal.log_warning(f"[DBD] Fog: {e}")

# ── Enemies ───────────────────────────────────────────────────────────────────
# Lurkers circle the combat area. Corrupt guards the Central Hub.

def place_enemies():
    unreal.log("[DBD] Enemies...")

    # 3 Lurkers at the edges of First Combat Area
    lurker_locs = [
        (v( 550, 1500, 100), "Lurker_CombatE"),
        (v(-550, 1500, 100), "Lurker_CombatW"),
        (v(   0, 1800, 100), "Lurker_CombatN"),
    ]
    for loc, label in lurker_locs:
        bp("/Game/Characters/Lurker/BP_Lurker", loc, label)

    # 2 Corrupt near Central Hub
    corrupt_locs = [
        (v( 300, 2500, 100), "Corrupt_Hub_1"),
        (v(-500, 2600, 100), "Corrupt_Hub_2"),
    ]
    for loc, label in corrupt_locs:
        bp("/Game/Characters/Corrupt/BP_Corrupt", loc, label)

# ── Main ──────────────────────────────────────────────────────────────────────

def main():
    unreal.log("[DBD] === Ashen Rise Block-out BEGIN ===")
    unreal.log("[DBD] Layout: Resurrection Crater → Combat Area → Hub → Ridge")

    steps = [
        ("Ground",                 place_ground),
        ("Resurrection Crater",    place_resurrection_crater),
        ("First Combat Area",      place_combat_area),
        ("Echo Spawn Area",        place_echo_area),
        ("Grace Event Debris",     place_grace_event_debris),
        ("Central Ruins Hub",      place_central_hub),
        ("Collapsed Archway",      place_collapsed_archway),
        ("Broken Tower",           place_broken_tower),
        ("Ridge",                  place_ridge),
        ("Boundary Walls",         place_boundary_walls),
        ("NavMesh Volume",         place_navmesh),
        ("Atmosphere",             place_atmosphere),
        ("Enemies",                place_enemies),
    ]

    with unreal.ScopedSlowTask(len(steps), "Building Ashen Rise...") as task:
        task.make_dialog(True)
        for label, fn in steps:
            task.enter_progress_frame(1, label)
            fn()

    eal.save_current_level()

    unreal.log("[DBD] === Ashen Rise Block-out COMPLETE ===")
    unreal.log("[DBD]")
    unreal.log("[DBD] Manual steps still needed:")
    unreal.log("[DBD]   1. Build > Build Paths          (generate NavMesh, press P to verify)")
    unreal.log("[DBD]   2. World Settings               (Game Mode = DBDGameMode, Pawn = BP_Auren)")
    unreal.log("[DBD]   3. Move Player Start             (place inside Resurrection Crater at 0,0,100)")
    unreal.log("[DBD]   4. Add Box Trigger at Echo Area  (wire to Echo spawn event)")
    unreal.log("[DBD]   5. Add Box Trigger at Ridge      (wire to Soren cutscene)")
    unreal.log("[DBD]   6. Add Box Trigger at S exit     (wire to load Veilwood)")
    unreal.log("[DBD]   7. GraceDebris actors            (hide at start, reveal on Grace event)")

main()
