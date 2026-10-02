"""
Imports every WAV in Tools/audio/out/ into /Game/Audio/ and marks the loops.

    UnrealEditor-Cmd.exe <uproject> -run=pythonscript -script=Tools/audio/import_audio.py -unattended -nosplash -nullrhi
(launch it hidden: see hidden.ps1 in the session notes)
"""
import os
import unreal

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, "out")
DEST = "/Game/Audio"
LOOPS = {"Amb_Ash", "Amb_Veil", "Amb_Cath", "Amb_Dawn", "Amb_Menu", "Mus_Soren", "Light_Shimmer", "Beam_Loop"}

tasks = []
for f in sorted(os.listdir(OUT)):
    if not f.lower().endswith(".wav"):
        continue
    t = unreal.AssetImportTask()
    t.set_editor_property("filename", os.path.join(OUT, f))
    t.set_editor_property("destination_path", DEST)
    t.set_editor_property("destination_name", os.path.splitext(f)[0])
    t.set_editor_property("replace_existing", True)
    t.set_editor_property("automated", True)
    t.set_editor_property("save", True)
    tasks.append(t)

unreal.AssetToolsHelpers.get_asset_tools().import_asset_tasks(tasks)

for t in tasks:
    name = t.get_editor_property("destination_name")
    asset = unreal.EditorAssetLibrary.load_asset("%s/%s" % (DEST, name))
    if not asset:
        unreal.log_error("audio import FAILED: " + name)
        continue
    asset.set_editor_property("looping", name in LOOPS)
    unreal.EditorAssetLibrary.save_loaded_asset(asset)
    unreal.log("audio imported: %s looping=%s" % (name, name in LOOPS))
