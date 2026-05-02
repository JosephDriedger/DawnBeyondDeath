"""
Dawn Beyond Death — UE5 Asset Rename Script
Run from UE5: Edit > Execute Python Script > select this file

Renames all auto-generated import names to proper UE5 conventions:
  texture_0                   → T_CharName_D
  Material_1                  → M_CharName
  SK_CharName_Rigged          → SK_CharName
  SK_CharName_Rigged_Skeleton → SKEL_CharName
  SK_CharName_Rigged_PhysicsAsset → PA_CharName
  SceneImport_SK_CharName_Rigged  → moved to _Import/ subfolder
"""

import unreal

eal = unreal.EditorAssetLibrary

RENAMES = [
    # ── Auren ────────────────────────────────────────────────────────────────
    ("/Game/Characters/Auren/texture_0",                       "/Game/Characters/Auren/T_Auren_D"),
    ("/Game/Characters/Auren/Material_1",                      "/Game/Characters/Auren/M_Auren"),
    ("/Game/Characters/Auren/SK_Auren_Rigged",                 "/Game/Characters/Auren/SK_Auren"),
    ("/Game/Characters/Auren/SK_Auren_Rigged_Skeleton",        "/Game/Characters/Auren/SKEL_Auren"),
    ("/Game/Characters/Auren/SK_Auren_Rigged_PhysicsAsset",    "/Game/Characters/Auren/PA_Auren"),
    ("/Game/Characters/Auren/SceneImport_SK_Auren_Rigged",     "/Game/Characters/Auren/_Import/SceneImport_Auren"),

    # ── Soren ────────────────────────────────────────────────────────────────
    ("/Game/Characters/Soren/texture_0",                       "/Game/Characters/Soren/T_Soren_D"),
    ("/Game/Characters/Soren/Material_1",                      "/Game/Characters/Soren/M_Soren"),
    ("/Game/Characters/Soren/SK_Soren_Rigged",                 "/Game/Characters/Soren/SK_Soren"),
    ("/Game/Characters/Soren/SK_Soren_Rigged_Skeleton",        "/Game/Characters/Soren/SKEL_Soren"),
    ("/Game/Characters/Soren/SK_Soren_Rigged_PhysicsAsset",    "/Game/Characters/Soren/PA_Soren"),
    ("/Game/Characters/Soren/SceneImport_SK_Soren_Rigged",     "/Game/Characters/Soren/_Import/SceneImport_Soren"),

    # ── Corrupt ──────────────────────────────────────────────────────────────
    ("/Game/Characters/Corrupt/texture_0",                     "/Game/Characters/Corrupt/T_Corrupt_D"),
    ("/Game/Characters/Corrupt/Material_1",                    "/Game/Characters/Corrupt/M_Corrupt"),
    ("/Game/Characters/Corrupt/SK_Corrupt_Rigged",             "/Game/Characters/Corrupt/SK_Corrupt"),
    ("/Game/Characters/Corrupt/SK_Corrupt_Rigged_Skeleton",    "/Game/Characters/Corrupt/SKEL_Corrupt"),
    ("/Game/Characters/Corrupt/SK_Corrupt_Rigged_PhysicsAsset","/Game/Characters/Corrupt/PA_Corrupt"),
    ("/Game/Characters/Corrupt/SceneImport_SK_Corrupt_Rigged", "/Game/Characters/Corrupt/_Import/SceneImport_Corrupt"),

    # ── Lurker ───────────────────────────────────────────────────────────────
    ("/Game/Characters/Lurker/texture_0",                      "/Game/Characters/Lurker/T_Lurker_D"),
    ("/Game/Characters/Lurker/Material_1",                     "/Game/Characters/Lurker/M_Lurker"),
    ("/Game/Characters/Lurker/SK_Lurker_Rigged",               "/Game/Characters/Lurker/SK_Lurker"),
    ("/Game/Characters/Lurker/SK_Lurker_Rigged_Skeleton",      "/Game/Characters/Lurker/SKEL_Lurker"),
    ("/Game/Characters/Lurker/SK_Lurker_Rigged_PhysicsAsset",  "/Game/Characters/Lurker/PA_Lurker"),
    ("/Game/Characters/Lurker/SceneImport_SK_Lurker_Rigged",   "/Game/Characters/Lurker/_Import/SceneImport_Lurker"),
]


def main():
    ok = 0
    fail = 0

    with unreal.ScopedSlowTask(len(RENAMES), "Renaming Dawn Beyond Death assets…") as slow:
        slow.make_dialog(True)

        for src, dst in RENAMES:
            if slow.should_cancel():
                break
            slow.enter_progress_frame(1, f"{src.split('/')[-1]}  →  {dst.split('/')[-1]}")

            if not eal.does_asset_exist(src):
                unreal.log_warning(f"[DBD] SKIP (not found): {src}")
                continue

            if eal.does_asset_exist(dst):
                unreal.log_warning(f"[DBD] SKIP (destination exists): {dst}")
                continue

            success = eal.rename_asset(src, dst)
            if success:
                unreal.log(f"[DBD] ✓  {src.split('/')[-1]}  →  {dst.split('/')[-1]}")
                ok += 1
            else:
                unreal.log_error(f"[DBD] ✗  Failed to rename: {src}")
                fail += 1

    unreal.log(f"[DBD] Rename complete — {ok} succeeded, {fail} failed.")


main()
