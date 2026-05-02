"""
Dawn Beyond Death — UE5 Character Import Script
Run from UE5: Edit > Execute Python Script > select this file
Imports all four rigged FBX files as Skeletal Meshes with textures and physics assets.
"""

import unreal

CHARACTERS = [
    {
        "name":  "Auren",
        "fbx":   r"D:\DawnBeyondDeath\Dawn_Beyond_Death\Content\Characters\Auren\SK_Auren_Rigged.fbx",
        "dest":  "/Game/Characters/Auren",
        "asset": "SK_Auren",
    },
    {
        "name":  "Soren",
        "fbx":   r"D:\DawnBeyondDeath\Dawn_Beyond_Death\Content\Characters\Soren\SK_Soren_Rigged.fbx",
        "dest":  "/Game/Characters/Soren",
        "asset": "SK_Soren",
    },
    {
        "name":  "Corrupt",
        "fbx":   r"D:\DawnBeyondDeath\Dawn_Beyond_Death\Content\Characters\Corrupt\SK_Corrupt_Rigged.fbx",
        "dest":  "/Game/Characters/Corrupt",
        "asset": "SK_Corrupt",
    },
    {
        "name":  "Lurker",
        "fbx":   r"D:\DawnBeyondDeath\Dawn_Beyond_Death\Content\Characters\Lurker\SK_Lurker_Rigged.fbx",
        "dest":  "/Game/Characters/Lurker",
        "asset": "SK_Lurker",
    },
]


def build_import_task(char: dict) -> unreal.AssetImportTask:
    # ── FBX options ──────────────────────────────────────────────────────────
    ui = unreal.FbxImportUI()
    ui.import_mesh        = True
    ui.import_textures    = True
    ui.import_materials   = True
    ui.import_animations  = False
    ui.create_physics_asset = True
    ui.mesh_type_to_import  = unreal.FBXImportType.FBXIT_SKELETAL_MESH

    sk = ui.skeletal_mesh_import_data
    sk.import_morph_targets            = False
    sk.update_skeleton_reference_pose  = True
    sk.use_t0_as_ref_pose              = True
    sk.normal_import_method = unreal.FBXNormalImportMethod.FBXNIM_IMPORT_NORMALS

    # ── Task ─────────────────────────────────────────────────────────────────
    task = unreal.AssetImportTask()
    task.filename         = char["fbx"]
    task.destination_path = char["dest"]
    task.destination_name = char["asset"]
    task.replace_existing = True
    task.automated        = True   # no dialogs
    task.save             = True
    task.options          = ui

    return task


def main():
    asset_tools = unreal.AssetToolsHelpers.get_asset_tools()
    tasks       = [build_import_task(c) for c in CHARACTERS]

    with unreal.ScopedSlowTask(len(tasks), "Importing Dawn Beyond Death characters…") as slow:
        slow.make_dialog(True)
        for i, (task, char) in enumerate(zip(tasks, CHARACTERS)):
            if slow.should_cancel():
                break
            slow.enter_progress_frame(1, f"Importing {char['name']}…")
            asset_tools.import_asset_tasks([task])

            if task.imported_object_paths:
                unreal.log(f"[DBD] ✓ {char['name']} → {task.imported_object_paths}")
            else:
                unreal.log_warning(f"[DBD] ✗ {char['name']} — no assets created. Check Output Log.")

    unreal.log("[DBD] Character import complete.")


main()
