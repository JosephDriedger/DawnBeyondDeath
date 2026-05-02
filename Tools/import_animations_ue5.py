"""
Dawn Beyond Death — Animation Import Script
Run from UE5: Edit > Execute Python Script > select this file

Imports all Mixamo animation FBXs for Corrupt and Lurker.
Animations were downloaded Without Skin, so each FBX contains only
keyframe data — no mesh. The import targets the existing skeleton for
each character so bone names match correctly.

Output asset naming: A_CharacterName_AnimationName
Output paths:
  /Game/Characters/Corrupt/Animations/
  /Game/Characters/Lurker/Animations/
"""

import unreal

eal  = unreal.EditorAssetLibrary
atls = unreal.AssetToolsHelpers.get_asset_tools()

DOWNLOADS = "C:/Users/joeyd/Downloads"

# (fbx_filename_no_ext, dest_asset_name, character, skeleton_content_path)
# Skeleton paths match what rename_assets_ue5.py produced.
# If your skeleton has a different name, check the Content Browser and update below.
ANIMATIONS = [
    # ── Corrupt ───────────────────────────────────────────────────────────────
    ("Corrupt_Idle",    "A_Corrupt_Idle",   "Corrupt", "/Game/Characters/Corrupt/SKEL_Corrupt"),
    ("Corrupt_Walking", "A_Corrupt_Walk",   "Corrupt", "/Game/Characters/Corrupt/SKEL_Corrupt"),
    ("Corrupt_Running", "A_Corrupt_Run",    "Corrupt", "/Game/Characters/Corrupt/SKEL_Corrupt"),
    ("Corrupt_Attack",  "A_Corrupt_Attack", "Corrupt", "/Game/Characters/Corrupt/SKEL_Corrupt"),
    ("Corrupt_HIt",     "A_Corrupt_Hit",    "Corrupt", "/Game/Characters/Corrupt/SKEL_Corrupt"),
    ("Corrupt_Death",   "A_Corrupt_Death",  "Corrupt", "/Game/Characters/Corrupt/SKEL_Corrupt"),

    # ── Lurker ────────────────────────────────────────────────────────────────
    ("Lurker_Idle",     "A_Lurker_Idle",    "Lurker",  "/Game/Characters/Lurker/SKEL_Lurker"),
    ("Lurker_Walking",  "A_Lurker_Walk",    "Lurker",  "/Game/Characters/Lurker/SKEL_Lurker"),
    ("Lurker_Running",  "A_Lurker_Run",     "Lurker",  "/Game/Characters/Lurker/SKEL_Lurker"),
    ("Lurker_Attack",   "A_Lurker_Attack",  "Lurker",  "/Game/Characters/Lurker/SKEL_Lurker"),
    ("Lurker_Hit",      "A_Lurker_Hit",     "Lurker",  "/Game/Characters/Lurker/SKEL_Lurker"),
    ("Lurker_Death",    "A_Lurker_Death",   "Lurker",  "/Game/Characters/Lurker/SKEL_Lurker"),
]


def import_animation(fbx_name, asset_name, character, skeleton_path):
    dest_path = f"/Game/Characters/{character}/Animations"
    full_path  = f"{dest_path}/{asset_name}"

    if eal.does_asset_exist(full_path):
        unreal.log(f"[DBD] Already exists, skipping: {asset_name}")
        return

    # Load the existing skeleton — must match the one used when the mesh was imported
    skeleton = unreal.load_asset(skeleton_path)
    if not skeleton:
        unreal.log_warning(f"[DBD] Skeleton not found: {skeleton_path}  — skipping {asset_name}")
        return

    # Configure FBX import options for animation-only import.
    # import_as_skeletal = True and automated_import_should_detect_type = False
    # are required for "Without Skin" Mixamo FBXs — without them UE5's automated
    # importer fails to recognise the animation data and reports "no data to import".
    import_ui = unreal.FbxImportUI()
    import_ui.import_mesh                        = False
    import_ui.import_as_skeletal                 = True
    import_ui.import_textures                    = False
    import_ui.import_materials                   = False
    import_ui.import_animations                  = True
    import_ui.automated_import_should_detect_type = False
    import_ui.skeleton                           = skeleton

    anim_data = import_ui.anim_sequence_import_data
    anim_data.set_editor_property(
        "animation_length", unreal.FBXAnimationLengthImportType.FBXALIT_EXPORTED_TIME)
    anim_data.set_editor_property("import_translation", unreal.Vector(0, 0, 0))
    anim_data.set_editor_property("import_rotation",    unreal.Rotator(0, 0, 0))
    anim_data.set_editor_property("import_uniform_scale", 1.0)
    anim_data.set_editor_property("remove_redundant_keys", True)

    task                  = unreal.AssetImportTask()
    task.filename         = f"{DOWNLOADS}/{fbx_name}.fbx"
    task.destination_path = dest_path
    task.destination_name = asset_name
    task.replace_existing = False
    task.automated        = True
    task.save             = True
    task.options          = import_ui

    atls.import_asset_tasks([task])

    if task.imported_object_paths:
        unreal.log(f"[DBD] ✓ Imported: {asset_name}")
    else:
        unreal.log_warning(f"[DBD] ✗ Failed:    {asset_name}  ({fbx_name}.fbx)")


def main():
    total = len(ANIMATIONS)
    with unreal.ScopedSlowTask(total, "Importing DBD animations…") as slow:
        slow.make_dialog(True)
        for entry in ANIMATIONS:
            fbx_name, asset_name, character, skel_path = entry
            slow.enter_progress_frame(1, f"Importing {asset_name}…")
            import_animation(fbx_name, asset_name, character, skel_path)

    unreal.log("[DBD] Animation import complete.")


main()
