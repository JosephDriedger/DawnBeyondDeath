"""
Create IA_Pause and map it to Escape in IMC_Default (run headless in UE):

    UnrealEditor-Cmd.exe <project> -run=pythonscript -script=Tools/input/make_pause_input.py -unattended -nosplash -nullrhi
"""
import unreal

ACTIONS_PATH = "/Game/Input/Actions"
IMC_PATH = "/Game/Input/IMC_Default"

tools = unreal.AssetToolsHelpers.get_asset_tools()
eal = unreal.EditorAssetLibrary


def make_pause_action():
    full = ACTIONS_PATH + "/IA_Pause"
    if eal.does_asset_exist(full):
        return unreal.load_asset(full)
    factory = unreal.DataAssetFactory()
    factory.set_editor_property("data_asset_class", unreal.InputAction)
    action = tools.create_asset("IA_Pause", ACTIONS_PATH, unreal.InputAction, factory)
    action.set_editor_property("value_type", unreal.InputActionValueType.BOOLEAN)
    eal.save_asset(full)
    unreal.log("[input] created IA_Pause")
    return action


def add_mapping(ctx, action, key_name):
    default_mappings = ctx.get_editor_property("default_key_mappings")
    existing = default_mappings.get_editor_property("mappings")
    for m in existing:
        m_action = m.get_editor_property("action")
        m_key = m.get_editor_property("key")
        if m_action == action and m_key.get_editor_property("key_name") == key_name:
            unreal.log_warning("[input] %s -> IA_Pause already mapped" % key_name)
            return False

    key = unreal.Key()
    key.set_editor_property("key_name", key_name)
    ctx.map_key(action, key)
    unreal.log_warning("[input] mapped %s -> IA_Pause in IMC_Default" % key_name)
    return True


def add_escape_mapping(action):
    ctx = unreal.load_asset(IMC_PATH)
    if not ctx:
        unreal.log_error("[input] IMC_Default not found at " + IMC_PATH)
        return

    changed = False
    changed |= add_mapping(ctx, action, "Escape")
    changed |= add_mapping(ctx, action, "Gamepad_Special_Right")  # Menu/Start button
    if changed:
        # MapKey doesn't dirty the package itself - force the save.
        eal.save_asset(IMC_PATH, only_if_is_dirty=False)


action = make_pause_action()
add_escape_mapping(action)
unreal.log_warning("[input] done")
