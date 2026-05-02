import bpy
import os
from mathutils import Vector

CHARS_PATH = r"D:\DawnBeyondDeath\Dawn_Beyond_Death\Content\Characters"

CHARACTERS = {
    # target_h = total mesh height in metres (wings included for winged chars).
    # 2.85 m total ≈ 1.90 m body for characters with wings that span ~50 % above the head.
    "Auren":   {"has_wings": True,  "target_h": 2.85},
    "Soren":   {"has_wings": True,  "target_h": 2.85},
    "Corrupt": {"has_wings": False, "target_h": 1.90},
    "Lurker":  {"has_wings": False, "target_h": 1.90},
}


# ── Scene helpers ─────────────────────────────────────────────────────────────

def clear_scene():
    bpy.ops.object.select_all(action='SELECT')
    bpy.ops.object.delete(use_global=False)
    for block in list(bpy.data.meshes):
        bpy.data.meshes.remove(block)
    for block in list(bpy.data.armatures):
        bpy.data.armatures.remove(block)
    for block in list(bpy.data.objects):
        bpy.data.objects.remove(block)


def import_fbx(path):
    bpy.ops.import_scene.fbx(filepath=path, use_anim=False)

    # Remove any armature the FBX brought in (skinned meshes embed a skeleton)
    bpy.ops.object.select_all(action='DESELECT')
    for obj in list(bpy.context.scene.objects):
        if obj.type == 'ARMATURE':
            obj.select_set(True)
    bpy.ops.object.delete()

    # Strip leftover armature modifiers from the mesh
    for obj in bpy.context.scene.objects:
        if obj.type == 'MESH':
            for mod in list(obj.modifiers):
                if mod.type == 'ARMATURE':
                    obj.modifiers.remove(mod)

    # Apply all transforms so bounding box is in true world space
    bpy.ops.object.select_all(action='SELECT')
    bpy.ops.object.transform_apply(location=True, rotation=True, scale=True)


def get_largest_mesh():
    largest, most = None, 0
    for obj in bpy.context.scene.objects:
        if obj.type == 'MESH':
            n = len(obj.data.vertices)
            if n > most:
                most, largest = n, obj
    return largest


def world_bbox(obj):
    corners = [obj.matrix_world @ Vector(c) for c in obj.bound_box]
    xs = [c.x for c in corners]
    ys = [c.y for c in corners]
    zs = [c.z for c in corners]
    return min(xs), max(xs), min(ys), max(ys), min(zs), max(zs)


# ── Normalise ─────────────────────────────────────────────────────────────────

def normalize_height(mesh_obj, target_h):
    mn_x, mx_x, mn_y, mx_y, mn_z, mx_z = world_bbox(mesh_obj)
    current_h = mx_z - mn_z
    if current_h < 0.001:
        print("  WARN: mesh height near zero, skipping normalise")
        return
    factor = target_h / current_h
    mesh_obj.scale = (mesh_obj.scale.x * factor,
                      mesh_obj.scale.y * factor,
                      mesh_obj.scale.z * factor)
    bpy.ops.object.select_all(action='DESELECT')
    mesh_obj.select_set(True)
    bpy.context.view_layer.objects.active = mesh_obj
    bpy.ops.object.transform_apply(location=False, rotation=False, scale=True)
    print(f"  Normalised: {current_h:.3f} m → {target_h:.3f} m  (×{factor:.3f})")


# ── Vertex analysis helpers ───────────────────────────────────────────────────

def get_verts_world(mesh_obj):
    """Return all vertex positions in world space."""
    m = mesh_obj.matrix_world
    return [m @ v.co for v in mesh_obj.data.vertices]


def extremal_centroid(verts, z_lo, z_hi, positive_x, cx, cy, top_pct=4):
    """
    Filter vertices to Z band, pick the top_pct% furthest from the X centre
    on the requested side (+X if positive_x else -X), return their centroid.
    Returns None if no vertices survive the filter.
    """
    band = [v for v in verts if z_lo <= v.z <= z_hi]
    if positive_x:
        band = [v for v in band if v.x > cx]
        band.sort(key=lambda v: -(v.x - cx))
    else:
        band = [v for v in band if v.x < cx]
        band.sort(key=lambda v: -(cx - v.x))

    if not band:
        return None

    n = max(1, len(band) * top_pct // 100)
    top = band[:n]
    return Vector((
        sum(v.x for v in top) / len(top),
        sum(v.y for v in top) / len(top),
        sum(v.z for v in top) / len(top),
    ))


def lerp_v(a, b, t):
    return Vector((a.x + (b.x - a.x) * t,
                   a.y + (b.y - a.y) * t,
                   a.z + (b.z - a.z) * t))


# ── Rig builder ───────────────────────────────────────────────────────────────

def build_rig(mesh_obj, char_name, has_wings=False):
    mn_x, mx_x, mn_y, mx_y, mn_z, mx_z = world_bbox(mesh_obj)
    h  = mx_z - mn_z
    cx = (mn_x + mx_x) / 2
    cy = (mn_y + mx_y) / 2

    print(f"  bbox  X[{mn_x:.2f}→{mx_x:.2f}]  Y[{mn_y:.2f}→{mx_y:.2f}]"
          f"  Z[{mn_z:.2f}→{mx_z:.2f}]  h={h:.2f}")

    verts = get_verts_world(mesh_obj)

    def Z(r):
        return mn_z + h * r

    # ── Find actual joint positions from vertex geometry ──────────────────────
    # Arms: look in Z band 35–76 % to stay below wings but catch raised hands
    arm_lo, arm_hi = Z(0.35), Z(0.76)

    # +X side = character's anatomical LEFT (when facing -Y in Blender front view)
    hand_charL = extremal_centroid(verts, arm_lo, arm_hi, True,  cx, cy, top_pct=3)
    hand_charR = extremal_centroid(verts, arm_lo, arm_hi, False, cx, cy, top_pct=3)

    # Fallback if extremal search fails (shouldn't happen on a full mesh)
    arm_r = h * 0.34
    if hand_charL is None:
        hand_charL = Vector((cx + arm_r, cy, Z(0.44)))
    if hand_charR is None:
        hand_charR = Vector((cx - arm_r, cy, Z(0.44)))

    # Shoulders: fixed at spine top, just inside the extremal hand X
    shldr_charL = Vector((cx + h * 0.12, cy, Z(0.74)))
    shldr_charR = Vector((cx - h * 0.12, cy, Z(0.74)))

    # Elbows: 55 % of the way from shoulder to hand, nudged behind (+Y) for IK hint
    elbow_charL = lerp_v(shldr_charL, hand_charL, 0.55)
    elbow_charR = lerp_v(shldr_charR, hand_charR, 0.55)
    elbow_charL.y += h * 0.02
    elbow_charR.y += h * 0.02

    # Hand bone tail: extend slightly beyond the hand in the same direction
    def hand_tail(shldr, hand):
        d = hand - shldr
        if d.length < 0.001:
            return hand + Vector((0, 0, -h * 0.06))
        return hand + d.normalized() * (h * 0.07)

    hand_tail_L = hand_tail(shldr_charL, hand_charL)
    hand_tail_R = hand_tail(shldr_charR, hand_charR)

    # Feet: bottom 18 % of height, furthest X from centre each side
    foot_lo, foot_hi = Z(0.00), Z(0.18)
    foot_charL = extremal_centroid(verts, foot_lo, foot_hi, True,  cx, cy, top_pct=8)
    foot_charR = extremal_centroid(verts, foot_lo, foot_hi, False, cx, cy, top_pct=8)

    if foot_charL is None:
        foot_charL = Vector((cx + h * 0.10, cy, Z(0.05)))
    if foot_charR is None:
        foot_charR = Vector((cx - h * 0.10, cy, Z(0.05)))

    # Knees: 50 % of way from hip to foot, nudged forward (-Y) for IK hint
    hip_charL = Vector((foot_charL.x, cy, Z(0.50)))
    hip_charR = Vector((foot_charR.x, cy, Z(0.50)))

    knee_charL = lerp_v(hip_charL, foot_charL, 0.50)
    knee_charR = lerp_v(hip_charR, foot_charR, 0.50)
    knee_charL.y -= h * 0.02
    knee_charR.y -= h * 0.02

    print(f"  hand_L={hand_charL.x:.2f},{hand_charL.y:.2f},{hand_charL.z:.2f}"
          f"  hand_R={hand_charR.x:.2f},{hand_charR.y:.2f},{hand_charR.z:.2f}")
    print(f"  foot_L={foot_charL.x:.2f},{foot_charL.y:.2f}"
          f"  foot_R={foot_charR.x:.2f},{foot_charR.y:.2f}")

    # ── Create armature at world origin ───────────────────────────────────────
    bpy.ops.object.armature_add(enter_editmode=True, location=(0, 0, 0))
    arm_obj = bpy.context.active_object
    arm_obj.name = f"RIG_{char_name}"
    arm_obj.data.name = f"ARM_{char_name}"

    eb = arm_obj.data.edit_bones
    for b in list(eb):
        eb.remove(b)

    def bone(name, head, tail, parent=None):
        b = eb.new(name)
        b.head = Vector(head)
        b.tail = Vector(tail)
        if parent:
            b.parent = eb[parent]
        return b

    # ── Spine ─────────────────────────────────────────────────────────────────
    bone('root',     (cx, cy, mn_z),    (cx, cy, Z(0.04)))
    bone('pelvis',   (cx, cy, Z(0.50)), (cx, cy, Z(0.54)), 'root')
    bone('spine_01', (cx, cy, Z(0.50)), (cx, cy, Z(0.58)), 'pelvis')
    bone('spine_02', (cx, cy, Z(0.58)), (cx, cy, Z(0.66)), 'spine_01')
    bone('spine_03', (cx, cy, Z(0.66)), (cx, cy, Z(0.74)), 'spine_02')

    # ── Head ─────────────────────────────────────────────────────────────────
    bone('neck_01', (cx, cy, Z(0.74)), (cx, cy, Z(0.82)), 'spine_03')
    bone('head',    (cx, cy, Z(0.82)), (cx, cy, Z(1.00)), 'neck_01')

    # ── Left arm (character anatomical left = +X) ─────────────────────────────
    bone('clavicle_l', (cx + h * 0.03, cy, Z(0.74)),
                       (shldr_charL.x, shldr_charL.y, shldr_charL.z), 'spine_03')
    bone('upperarm_l', (shldr_charL.x, shldr_charL.y, shldr_charL.z),
                       (elbow_charL.x, elbow_charL.y, elbow_charL.z), 'clavicle_l')
    bone('lowerarm_l', (elbow_charL.x, elbow_charL.y, elbow_charL.z),
                       (hand_charL.x,  hand_charL.y,  hand_charL.z),  'upperarm_l')
    bone('hand_l',     (hand_charL.x,  hand_charL.y,  hand_charL.z),
                       (hand_tail_L.x, hand_tail_L.y, hand_tail_L.z), 'lowerarm_l')

    # ── Right arm (character anatomical right = -X) ───────────────────────────
    bone('clavicle_r', (cx - h * 0.03, cy, Z(0.74)),
                       (shldr_charR.x, shldr_charR.y, shldr_charR.z), 'spine_03')
    bone('upperarm_r', (shldr_charR.x, shldr_charR.y, shldr_charR.z),
                       (elbow_charR.x, elbow_charR.y, elbow_charR.z), 'clavicle_r')
    bone('lowerarm_r', (elbow_charR.x, elbow_charR.y, elbow_charR.z),
                       (hand_charR.x,  hand_charR.y,  hand_charR.z),  'upperarm_r')
    bone('hand_r',     (hand_charR.x,  hand_charR.y,  hand_charR.z),
                       (hand_tail_R.x, hand_tail_R.y, hand_tail_R.z), 'lowerarm_r')

    # ── Left leg (character anatomical left = +X) ─────────────────────────────
    bone('thigh_l', (hip_charL.x,   hip_charL.y,   hip_charL.z),
                    (knee_charL.x,  knee_charL.y,  knee_charL.z),  'pelvis')
    bone('calf_l',  (knee_charL.x,  knee_charL.y,  knee_charL.z),
                    (foot_charL.x,  foot_charL.y,  Z(0.05)),       'thigh_l')
    bone('foot_l',  (foot_charL.x,  foot_charL.y,  Z(0.05)),
                    (foot_charL.x,  foot_charL.y - h * 0.05, Z(0.02)), 'calf_l')

    # ── Right leg (character anatomical right = -X) ───────────────────────────
    bone('thigh_r', (hip_charR.x,   hip_charR.y,   hip_charR.z),
                    (knee_charR.x,  knee_charR.y,  knee_charR.z),  'pelvis')
    bone('calf_r',  (knee_charR.x,  knee_charR.y,  knee_charR.z),
                    (foot_charR.x,  foot_charR.y,  Z(0.05)),       'thigh_r')
    bone('foot_r',  (foot_charR.x,  foot_charR.y,  Z(0.05)),
                    (foot_charR.x,  foot_charR.y - h * 0.05, Z(0.02)), 'calf_r')

    # ── Wing bones (Auren + Soren) ────────────────────────────────────────────
    if has_wings:
        ws = (mx_x - mn_x) * 0.44
        bone('wing_l_01', (cx,             cy, Z(0.72)),
                          (cx + ws * 0.33, cy + h * 0.02, Z(0.82)), 'spine_03')
        bone('wing_l_02', (cx + ws * 0.33, cy + h * 0.02, Z(0.82)),
                          (cx + ws * 0.66, cy + h * 0.05, Z(0.76)), 'wing_l_01')
        bone('wing_l_03', (cx + ws * 0.66, cy + h * 0.05, Z(0.76)),
                          (cx + ws,         cy + h * 0.08, Z(0.65)), 'wing_l_02')

        bone('wing_r_01', (cx,             cy, Z(0.72)),
                          (cx - ws * 0.33, cy + h * 0.02, Z(0.82)), 'spine_03')
        bone('wing_r_02', (cx - ws * 0.33, cy + h * 0.02, Z(0.82)),
                          (cx - ws * 0.66, cy + h * 0.05, Z(0.76)), 'wing_r_01')
        bone('wing_r_03', (cx - ws * 0.66, cy + h * 0.05, Z(0.76)),
                          (cx - ws,         cy + h * 0.08, Z(0.65)), 'wing_r_02')

    bpy.ops.object.mode_set(mode='OBJECT')
    return arm_obj


# ── Weight paint + export ─────────────────────────────────────────────────────

def get_all_meshes():
    return [o for o in bpy.context.scene.objects if o.type == 'MESH']


def parent_all_with_weights(arm_obj):
    """Parent every mesh in the scene to the armature with automatic weights."""
    if bpy.context.mode != 'OBJECT':
        bpy.ops.object.mode_set(mode='OBJECT')

    for mesh_obj in get_all_meshes():
        print(f"    Weighting {mesh_obj.name}...")
        bpy.ops.object.select_all(action='DESELECT')
        mesh_obj.select_set(True)
        arm_obj.select_set(True)
        bpy.context.view_layer.objects.active = arm_obj
        bpy.context.view_layer.update()

        result = bpy.ops.object.parent_set(type='ARMATURE_AUTO')
        if 'FINISHED' not in result:
            # Fallback: manual parent + armature modifier + envelope weights
            print(f"    WARN: auto-weight failed ({result}), using envelope fallback")
            mesh_obj.parent = arm_obj
            mesh_obj.parent_type = 'OBJECT'
            mod = mesh_obj.modifiers.new(name='Armature', type='ARMATURE')
            mod.object = arm_obj
            mod.use_vertex_groups = True
            # Apply envelope weights
            bpy.ops.object.select_all(action='DESELECT')
            mesh_obj.select_set(True)
            bpy.context.view_layer.objects.active = mesh_obj
            bpy.ops.object.vertex_group_add()
            bpy.ops.paint.weight_from_bones(type='ENVELOPES')


def export_fbx(output_path, arm_obj):
    """Export armature + all meshes in the scene."""
    if bpy.context.mode != 'OBJECT':
        bpy.ops.object.mode_set(mode='OBJECT')

    bpy.ops.object.select_all(action='DESELECT')
    arm_obj.select_set(True)
    for mesh_obj in get_all_meshes():
        mesh_obj.select_set(True)
    bpy.context.view_layer.objects.active = arm_obj

    bpy.ops.export_scene.fbx(
        filepath=output_path,
        use_selection=True,
        object_types={'ARMATURE', 'MESH'},
        apply_unit_scale=True,
        apply_scale_options='FBX_SCALE_ALL',
        add_leaf_bones=False,
        primary_bone_axis='Y',
        secondary_bone_axis='X',
        use_armature_deform_only=False,
        bake_anim=False,
        axis_forward='-Z',
        axis_up='Y',
    )


# ── Main ──────────────────────────────────────────────────────────────────────

for char_name, config in CHARACTERS.items():
    fbx_in  = os.path.join(CHARS_PATH, char_name, f"SK_{char_name}.fbx")
    fbx_out = os.path.join(CHARS_PATH, char_name, f"SK_{char_name}_Rigged.fbx")

    print(f"\n{'='*50}\nRigging {char_name}...")

    if not os.path.exists(fbx_in):
        print(f"  SKIPPED — not found: {fbx_in}")
        continue

    clear_scene()
    import_fbx(fbx_in)

    mesh = get_largest_mesh()
    if not mesh:
        print(f"  ERROR — no mesh in scene")
        continue

    all_meshes = get_all_meshes()
    print(f"  Found {len(all_meshes)} mesh object(s): {[m.name for m in all_meshes]}")
    print(f"  Primary mesh: {mesh.name}  ({len(mesh.data.vertices):,} verts)")
    normalize_height(mesh, config["target_h"])
    arm = build_rig(mesh, char_name, config.get("has_wings", False))
    parent_all_with_weights(arm)
    export_fbx(fbx_out, arm)
    print(f"  Saved → {fbx_out}")

print("\n✓ All characters rigged.")
