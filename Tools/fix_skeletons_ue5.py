"""
Dawn Beyond Death — Fix Skeleton References
Run from UE5: Edit > Execute Python Script > select this file

The skeleton property on SkeletalMesh is read-only in Python (UE5.5+).
This script runs Fix Up Redirectors to resolve references automatically,
then reports any meshes that still need manual assignment.
"""

import unreal

eal  = unreal.EditorAssetLibrary
atr  = unreal.AssetToolsHelpers.get_asset_tools()
areg = unreal.AssetRegistryHelpers.get_asset_registry()

CHARACTERS = ["Auren", "Soren", "Corrupt", "Lurker"]

def run_fix_up_redirectors():
    """Ask the editor to resolve all redirectors under /Game/Characters/."""
    unreal.log("[DBD] Running Fix Up Redirectors on /Game/Characters/ ...")

    # Collect all redirector assets under /Game/Characters/
    filter_ = unreal.ARFilter(
        package_paths=["/Game/Characters"],
        recursive_paths=True,
        class_names=["ObjectRedirector"]
    )
    redirectors = areg.get_assets(filter_)

    if not redirectors:
        unreal.log("[DBD] No redirectors found — either already fixed or rename created none.")
        return False

    redirector_objects = [unreal.load_asset(r.object_path) for r in redirectors if r]
    redirector_objects = [r for r in redirector_objects if r]

    if redirector_objects:
        atr.fix_up_redirectors(redirector_objects)
        unreal.log(f"[DBD] Fixed up {len(redirector_objects)} redirector(s).")
        return True

    return False

def check_mesh(char_name):
    """Verify the mesh now has a valid skeleton. Report if not."""
    mesh_path = f"/Game/Characters/{char_name}/SK_{char_name}"
    skel_path = f"/Game/Characters/{char_name}/SKEL_{char_name}"

    mesh = unreal.load_asset(mesh_path)
    if not mesh:
        unreal.log_warning(f"[DBD] ✗ Mesh not found: {mesh_path}")
        return False

    skeleton = unreal.load_asset(skel_path)
    if not skeleton:
        unreal.log_warning(f"[DBD] ✗ Skeleton not found: {skel_path}")
        return False

    # Check if the mesh's skeleton matches
    current_skel = mesh.get_editor_property("skeleton")
    if current_skel and current_skel.get_path_name().endswith(f"SKEL_{char_name}.SKEL_{char_name}"):
        unreal.log(f"[DBD] ✓ {char_name}: skeleton correctly assigned ({skel_path})")
        return True
    else:
        assigned = current_skel.get_path_name() if current_skel else "None"
        unreal.log_warning(
            f"[DBD] ✗ {char_name}: skeleton mismatch.\n"
            f"         Assigned : {assigned}\n"
            f"         Expected : {skel_path}\n"
            f"  → Fix manually: double-click SK_{char_name} → Asset Details → Skeleton → pick SKEL_{char_name}"
        )
        return False

def main():
    run_fix_up_redirectors()

    # Save all affected packages so redirector resolution is written to disk
    eal.save_directory("/Game/Characters/", only_if_is_dirty=True)

    unreal.log("[DBD] Verifying skeleton assignments...")
    all_ok = True
    with unreal.ScopedSlowTask(len(CHARACTERS), "Checking skeleton references...") as slow:
        slow.make_dialog(True)
        for char in CHARACTERS:
            slow.enter_progress_frame(1, f"Checking {char}...")
            ok = check_mesh(char)
            if not ok:
                all_ok = False

    if all_ok:
        unreal.log("[DBD] All skeletons assigned correctly. You can now import animations.")
    else:
        unreal.log_warning(
            "[DBD] Some skeletons still need manual assignment (see warnings above).\n"
            "  Open each SK_ mesh in the Skeletal Mesh Editor → Asset Details → Skeleton."
        )

main()
