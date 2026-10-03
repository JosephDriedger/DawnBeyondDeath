"""
Import the generated surface textures (make_textures.py) into /Game/World/Textures (run headless in UE, editor closed):

    UnrealEditor-Cmd.exe <project> -run=pythonscript -script=Tools/world/import_textures.py -unattended -nosplash -nullrhi

_D colour (sRGB), _N normal map (BC5, linear), _M masks (linear: R cavity, G roughness, B height).
"""
import os
import unreal

HERE = os.path.dirname(os.path.abspath(__file__))
SRC = os.path.join(HERE, "textures_out")
DEST = "/Game/World/Textures"
eal = unreal.EditorAssetLibrary

tasks = []
for f in sorted(os.listdir(SRC)):
    if not f.endswith(".png"):
        continue
    t = unreal.AssetImportTask()
    t.filename = os.path.join(SRC, f)
    t.destination_path = DEST
    t.replace_existing = True
    t.automated = True
    t.save = False
    tasks.append(t)
unreal.AssetToolsHelpers.get_asset_tools().import_asset_tasks(tasks)

for t in tasks:
    name = os.path.splitext(os.path.basename(t.filename))[0]
    tex = unreal.load_asset("%s/%s" % (DEST, name))
    if not tex:
        unreal.log_error("texture import FAILED: " + name)
        continue
    kind = name[-1]
    if kind == "N":
        tex.set_editor_property("compression_settings", unreal.TextureCompressionSettings.TC_NORMALMAP)
        tex.set_editor_property("srgb", False)
    elif kind == "M":
        tex.set_editor_property("compression_settings", unreal.TextureCompressionSettings.TC_MASKS)
        tex.set_editor_property("srgb", False)
    else:
        tex.set_editor_property("srgb", True)
    tex.set_editor_property("address_x", unreal.TextureAddress.TA_WRAP)
    tex.set_editor_property("address_y", unreal.TextureAddress.TA_WRAP)
    eal.save_asset("%s/%s" % (DEST, name), only_if_is_dirty=False)
    unreal.log("texture imported: " + name)
