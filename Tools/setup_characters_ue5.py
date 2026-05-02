"""
Dawn Beyond Death — Character Setup Script
Run from UE5: Edit > Execute Python Script > select this file  (requires Python Editor Script Plugin)

Does three things:
  1. Deletes the duplicate SK_*_Rigged skeletal mesh assets
  2. Imports the standalone texture PNGs (N, M, R, E maps) for each character
  3. Connects all textures into the auto-generated materials (Base Color, Normal, Metallic, Roughness, Emissive)
"""

import unreal

eal  = unreal.EditorAssetLibrary
mel  = unreal.MaterialEditingLibrary
atls = unreal.AssetToolsHelpers.get_asset_tools()

CONTENT = "D:/DawnBeyondDeath/Dawn_Beyond_Death/Content/Characters"

CHARACTERS = [
    {"name": "Auren",   "has_emissive": True},
    {"name": "Soren",   "has_emissive": True},
    {"name": "Corrupt", "has_emissive": True},
    {"name": "Lurker",  "has_emissive": False},
]


# ── 1. Delete duplicate _Rigged skeletal mesh assets ─────────────────────────

def delete_rigged_duplicates():
    for c in CHARACTERS:
        name = c["name"]
        path = f"/Game/Characters/{name}/SK_{name}_Rigged"
        if eal.does_asset_exist(path):
            eal.delete_asset(path)
            unreal.log(f"[DBD] Deleted duplicate: {path}")
        else:
            unreal.log(f"[DBD] Already clean (no duplicate): {path}")


# ── 2. Import standalone texture PNGs ────────────────────────────────────────

def import_texture(png_path: str, dest_path: str, dest_name: str, is_normal: bool = False):
    """Import a PNG as a UE5 texture asset. Returns the imported texture or None."""
    if eal.does_asset_exist(f"{dest_path}/{dest_name}"):
        unreal.log(f"[DBD] Texture exists, skipping: {dest_name}")
        return unreal.load_asset(f"{dest_path}/{dest_name}")

    task = unreal.AssetImportTask()
    task.filename         = png_path
    task.destination_path = dest_path
    task.destination_name = dest_name
    task.replace_existing = False
    task.automated        = True
    task.save             = True

    tex_opts = unreal.TextureFactory()
    task.factory = tex_opts

    atls.import_asset_tasks([task])

    if task.imported_object_paths:
        asset_path = task.imported_object_paths[0]
        texture = unreal.load_asset(asset_path)
        if texture and isinstance(texture, unreal.Texture2D):
            if is_normal:
                texture.set_editor_property("compression_settings",
                                            unreal.TextureCompressionSettings.TC_NORMALMAP)
                texture.set_editor_property("srgb", False)
            texture.post_edit_change()
            eal.save_asset(asset_path)
            unreal.log(f"[DBD] Imported texture: {dest_name}")
            return texture
    unreal.log_warning(f"[DBD] Failed to import texture: {png_path}")
    return None


def import_all_textures():
    imported = {}
    for c in CHARACTERS:
        name = c["name"]
        dest = f"/Game/Characters/{name}"
        base = f"{CONTENT}/{name}"
        imported[name] = {}

        # Normal map
        tex = import_texture(f"{base}/T_{name}_N.png", dest, f"T_{name}_N", is_normal=True)
        imported[name]["N"] = tex

        # Metallic
        tex = import_texture(f"{base}/T_{name}_M.png", dest, f"T_{name}_M")
        if tex:
            tex.set_editor_property("compression_settings",
                                    unreal.TextureCompressionSettings.TC_MASKS)
            tex.set_editor_property("srgb", False)
            tex.post_edit_change()
            eal.save_asset(f"{dest}/T_{name}_M")
        imported[name]["M"] = tex

        # Roughness
        tex = import_texture(f"{base}/T_{name}_R.png", dest, f"T_{name}_R")
        if tex:
            tex.set_editor_property("compression_settings",
                                    unreal.TextureCompressionSettings.TC_MASKS)
            tex.set_editor_property("srgb", False)
            tex.post_edit_change()
            eal.save_asset(f"{dest}/T_{name}_R")
        imported[name]["R"] = tex

        # Emissive (only some characters have it)
        if c["has_emissive"]:
            e_path = f"{base}/T_{name}_E.png"
            import os
            if os.path.exists(e_path.replace("/", "\\")):
                tex = import_texture(e_path, dest, f"T_{name}_E")
                imported[name]["E"] = tex
            else:
                imported[name]["E"] = None
        else:
            imported[name]["E"] = None

    return imported


# ── 3. Fix materials — connect all texture maps ───────────────────────────────

def connect_textures_to_material(char_name: str, textures: dict):
    mat_path = f"/Game/Characters/{char_name}/M_{char_name}"
    if not eal.does_asset_exist(mat_path):
        unreal.log_warning(f"[DBD] Material not found: {mat_path}")
        return

    material = unreal.load_asset(mat_path)
    if not material:
        unreal.log_warning(f"[DBD] Could not load material: {mat_path}")
        return

    dest_path = f"/Game/Characters/{char_name}"
    node_x = -400

    def add_tex_node(tex_asset, y_pos, prop, param_name):
        if not tex_asset:
            return
        node = mel.create_material_expression(
            material, unreal.MaterialExpressionTextureSampleParameter2D, node_x, y_pos)
        node.set_editor_property("texture", tex_asset)
        node.set_editor_property("parameter_name", param_name)
        mel.connect_material_property(node, "", prop)

    # Normal
    if textures.get("N"):
        add_tex_node(textures["N"],  200,
                     unreal.MaterialProperty.MP_NORMAL, f"T_{char_name}_N")

    # Metallic
    if textures.get("M"):
        node = mel.create_material_expression(
            material, unreal.MaterialExpressionTextureSampleParameter2D, node_x, 400)
        node.set_editor_property("texture", textures["M"])
        node.set_editor_property("parameter_name", f"T_{char_name}_M")
        # Use red channel for metallic
        mel.connect_material_property(node, "R", unreal.MaterialProperty.MP_METALLIC)

    # Roughness
    if textures.get("R"):
        node = mel.create_material_expression(
            material, unreal.MaterialExpressionTextureSampleParameter2D, node_x, 600)
        node.set_editor_property("texture", textures["R"])
        node.set_editor_property("parameter_name", f"T_{char_name}_R")
        mel.connect_material_property(node, "R", unreal.MaterialProperty.MP_ROUGHNESS)

    # Emissive
    if textures.get("E"):
        add_tex_node(textures["E"],  800,
                     unreal.MaterialProperty.MP_EMISSIVE_COLOR, f"T_{char_name}_E")

    mel.recompile_material(material)
    eal.save_asset(mat_path)
    unreal.log(f"[DBD] ✓ Material updated: M_{char_name}")


# ── Main ──────────────────────────────────────────────────────────────────────

def main():
    total = len(CHARACTERS)

    with unreal.ScopedSlowTask(3, "Setting up Dawn Beyond Death characters…") as slow:
        slow.make_dialog(True)

        slow.enter_progress_frame(1, "Deleting duplicate meshes…")
        delete_rigged_duplicates()

        slow.enter_progress_frame(1, "Importing textures…")
        imported_textures = import_all_textures()

        slow.enter_progress_frame(1, "Fixing materials…")
        for c in CHARACTERS:
            connect_textures_to_material(c["name"], imported_textures[c["name"]])

    unreal.log("[DBD] Character setup complete.")


main()
