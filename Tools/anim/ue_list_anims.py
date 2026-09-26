"""List every AnimSequence/Montage in the character folders (run in UE headless)."""
import unreal
ar = unreal.AssetRegistryHelpers.get_asset_registry()
out = []
for root in ("/Game/Characters/Auren", "/Game/Characters/Corrupt", "/Game/Characters/Lurker", "/Game/Characters/Soren"):
    for a in ar.get_assets_by_path(root, recursive=True):
        cls = str(a.asset_class_path.asset_name)
        if cls in ("AnimSequence", "AnimMontage", "BlendSpace", "BlendSpace1D", "AnimBlueprint", "Skeleton", "SkeletalMesh"):
            obj = a.get_asset()
            info = ""
            if cls == "AnimSequence":
                sk = obj.get_editor_property("skeleton")
                info = "len=%.3f rate=%s frames=%s skel=%s rootmotion=%s loop=%s" % (
                    obj.get_editor_property("sequence_length"), obj.get_editor_property("target_frame_rate") if False else "",
                    obj.get_number_of_sampled_keys() if hasattr(obj, "get_number_of_sampled_keys") else "?",
                    sk.get_name() if sk else None, obj.get_editor_property("enable_root_motion"), "")
            elif cls == "AnimMontage":
                info = "len=%.3f" % obj.get_play_length()
            out.append("%s | %s | %s" % (cls, str(a.package_name), info))
open("D:/DawnBeyondDeath/Tools/anim/_ue_anims.txt", "w").write("\n".join(sorted(out)))
unreal.log("LISTED %d" % len(out))
