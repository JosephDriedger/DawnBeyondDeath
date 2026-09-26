"""
Create the generated region levels (each is empty apart from a DBDRegionActor and a PlayerStart):

    UnrealEditor-Cmd.exe <project> -run=pythonscript -script=Tools/world/make_maps.py -unattended -nosplash -nullrhi
"""
import unreal

MAPS = [
    ("Lvl_AshenRise", "ASHEN_RISE"),
    ("Lvl_Veilwood", "VEILWOOD"),
    ("Lvl_CathedralOfSilence", "CATHEDRAL"),
    ("Lvl_BreakingDawn", "BREAKING_DAWN"),
]
FOLDER = "/Game/Maps/Regions"
LOG = []


def main():
    les = unreal.get_editor_subsystem(unreal.LevelEditorSubsystem)
    eas = unreal.get_editor_subsystem(unreal.EditorActorSubsystem)
    if not unreal.EditorAssetLibrary.does_directory_exist(FOLDER):
        unreal.EditorAssetLibrary.make_directory(FOLDER)
    only = None
    for name, enum_name in MAPS:
        path = "%s/%s" % (FOLDER, name)
        if unreal.EditorAssetLibrary.does_asset_exist(path):
            unreal.EditorAssetLibrary.delete_asset(path)
        if not hasattr(unreal.DBDRegion, enum_name):
            LOG.append("skip %s (no enum %s yet)" % (name, enum_name))
            continue
        les.new_level(path)
        actor = eas.spawn_actor_from_class(unreal.DBDRegionActor, unreal.Vector(0, 0, 0))
        actor.set_editor_property("region", getattr(unreal.DBDRegion, enum_name))
        actor.set_actor_label("Region_" + enum_name)
        eas.spawn_actor_from_class(unreal.PlayerStart, unreal.Vector(0, 0, 500))
        les.save_current_level()
        LOG.append("made " + path)
    open("D:/DawnBeyondDeath/Tools/world/_last_maps.txt", "w").write("\n".join(LOG))


main()
