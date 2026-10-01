"""
Create IA_LightStep and IA_Sanctum and map them in IMC_Default (run headless in UE):

    UnrealEditor-Cmd.exe <project> -run=pythonscript -script=Tools/input/make_ability_inputs.py -unattended -nosplash -nullrhi

Light Step: Q / gamepad B.  Sanctum: F / gamepad X.  (FINALE.md §2)
Refuses to map a key that IMC_Default already uses for something else.
"""
import unreal

ACTIONS_PATH = "/Game/Input/Actions"
IMC_PATH = "/Game/Input/IMC_Default"

ABILITIES = {
    "IA_LightStep": ["Q", "Gamepad_FaceButton_Right"],
    "IA_Sanctum": ["F", "Gamepad_FaceButton_Left"],
}

tools = unreal.AssetToolsHelpers.get_asset_tools()
eal = unreal.EditorAssetLibrary


def make_action(name):
    full = ACTIONS_PATH + "/" + name
    if eal.does_asset_exist(full):
        return unreal.load_asset(full)
    factory = unreal.DataAssetFactory()
    factory.set_editor_property("data_asset_class", unreal.InputAction)
    action = tools.create_asset(name, ACTIONS_PATH, unreal.InputAction, factory)
    action.set_editor_property("value_type", unreal.InputActionValueType.BOOLEAN)
    eal.save_asset(full)
    unreal.log_warning("[input] created " + name)
    return action


ctx = unreal.load_asset(IMC_PATH)
if not ctx:
    raise RuntimeError("IMC_Default not found at " + IMC_PATH)

mappings = ctx.get_editor_property("default_key_mappings").get_editor_property("mappings")
used = {}
for m in mappings:
    a = m.get_editor_property("action")
    used[str(m.get_editor_property("key").get_editor_property("key_name"))] = a.get_name() if a else "None"
unreal.log_warning("[input] existing mappings: " + ", ".join("%s->%s" % kv for kv in sorted(used.items())))

changed = False
for name, keys in ABILITIES.items():
    action = make_action(name)
    for key_name in keys:
        owner = used.get(key_name)
        if owner == name:
            unreal.log_warning("[input] %s -> %s already mapped" % (key_name, name))
            continue
        if owner:
            unreal.log_error("[input] %s is already used by %s - not mapping it to %s" % (key_name, owner, name))
            continue
        key = unreal.Key()
        key.set_editor_property("key_name", key_name)
        ctx.map_key(action, key)
        unreal.log_warning("[input] mapped %s -> %s" % (key_name, name))
        changed = True

if changed:
    # MapKey doesn't dirty the package itself - force the save.
    eal.save_asset(IMC_PATH, only_if_is_dirty=False)
