"""
Bake the procedural clips (Tools/anim/_bake/*.json) into UAnimSequence assets.

Run headless:
    UnrealEditor-Cmd.exe <project> -run=pythonscript -script=Tools/anim/ue_bake.py -unattended -nosplash -nullrhi
Environment:  DBD_BAKE_ONLY=Lurker,Corrupt   limit characters
              DBD_BAKE_CLIP=Lurker_Idle      limit to one asset (testing)

Existing sequences are overwritten in place (same asset path) so ABPs and montages keep their references;
new sequences are created next to them.  Afterwards every touched sequence is verified by reading a few frames
back through the AnimPose API and comparing them with the source keys.
"""
import json
import math
import os

import unreal

BAKE = "D:/DawnBeyondDeath/Tools/anim/_bake"
CHARS = {
    "Auren": ("/Game/Characters/Auren/Animations", "/Game/Characters/Auren/SKEL_Auren"),
    "Corrupt": ("/Game/Characters/Corrupt/Animations", "/Game/Characters/Corrupt/SKEL_Corrupt"),
    "Lurker": ("/Game/Characters/Lurker/Animations", "/Game/Characters/Lurker/SKEL_Lurker"),
    "Soren": ("/Game/Characters/Soren/Animations", "/Game/Characters/Soren/SKEL_Soren"),
}
EAL = unreal.EditorAssetLibrary
LOG = []


def log(msg):
    LOG.append(msg)
    unreal.log("[bake] " + msg)


def get_or_create(folder, name, skeleton):
    path = folder + "/" + name
    if EAL.does_asset_exist(path):
        seq = unreal.load_asset(path)
        if seq.get_editor_property("skeleton") != skeleton:
            log("WARN %s has a different skeleton" % path)
        return seq, False
    tools = unreal.AssetToolsHelpers.get_asset_tools()
    fac = unreal.AnimSequenceFactory()
    fac.set_editor_property("target_skeleton", skeleton)
    seq = tools.create_asset(name, folder, unreal.AnimSequence, fac)
    return seq, True


def write_clip(seq, clip, bones):
    ctrl = seq.get_editor_property("controller")
    frames = clip["frames"]
    ctrl.open_bracket(unreal.Text("Bake procedural clip"), False)
    ctrl.remove_all_bone_tracks(False)
    ctrl.set_frame_rate(unreal.FrameRate(clip["fps"], 1), False)
    ctrl.set_number_of_frames(unreal.FrameNumber(frames), False)
    one = unreal.Vector(1.0, 1.0, 1.0)
    for b in bones:
        tr = clip["tracks"][b]
        ctrl.add_bone_curve(unreal.Name(b), False)
        pos = [unreal.Vector(*p) for p in tr["t"]]
        rot = [unreal.Quat(*q) for q in tr["q"]]
        ctrl.set_bone_track_keys(unreal.Name(b), pos, rot, [one] * len(pos), False)
    ctrl.close_bracket(False)
    seq.set_editor_property("enable_root_motion", False)


def verify(seq, clip, bones):
    """Compare a handful of frames against the source keys.  Returns max quaternion error."""
    frames = clip["frames"]
    fps = clip["fps"]
    worst = 0.0
    opts = unreal.AnimPoseEvaluationOptions()
    for f in sorted(set([0, frames // 3, (2 * frames) // 3, frames])):
        pose = seq.get_anim_pose_at_time(f / float(fps), opts)
        for b in ("Hips", "Spine", "LeftArm", "RightLeg", "Head"):
            t = unreal.AnimPoseExtensions.get_bone_pose(pose, unreal.Name(b), unreal.AnimPoseSpaces.LOCAL)
            q = t.rotation
            sq = clip["tracks"][b]["q"][f]
            d = abs(q.x * sq[0] + q.y * sq[1] + q.z * sq[2] + q.w * sq[3])
            worst = max(worst, 1.0 - min(d, 1.0))
    return worst


MONTAGES = {   # montage asset -> the sequence it wraps (its slot segment is re-fitted to the new sequence length)
    "/Game/Characters/Lurker/Animations/AM_Lurker_Attack": "/Game/Characters/Lurker/Animations/Lurker_Attack",
    "/Game/Characters/Auren/Animations/AM_Auren_Attack_01": "/Game/Characters/Auren/Animations/Auren_Attack_01",
    "/Game/Characters/Auren/Animations/AM_Auren_Attack_02": "/Game/Characters/Auren/Animations/Auren_Attack_02",
    "/Game/Characters/Auren/Animations/AM_Auren_ChargedAttack": "/Game/Characters/Auren/Animations/Auren_ChargedAttack",
    "/Game/Characters/Auren/Animations/AM_Auren_Dash": "/Game/Characters/Auren/Animations/Auren_Dash",
    "/Game/Characters/Auren/Animations/AM_Auren_Death_Front_01": "/Game/Characters/Auren/Animations/Auren_Death_Front_01",
    "/Game/Characters/Auren/Animations/AM_Auren_HitReact_Back_Med_01": "/Game/Characters/Auren/Animations/Auren_HitReact_Back_Med_01",
    "/Game/Characters/Auren/Animations/AM_Auren_HitReact_Front_Lgt_01": "/Game/Characters/Auren/Animations/Auren_HitReact_Front_Lgt_01",
}


def fix_montages(baked_paths):
    for mpath, spath in MONTAGES.items():
        if spath not in baked_paths or not EAL.does_asset_exist(mpath):
            continue
        m = unreal.load_asset(mpath)
        seq = unreal.load_asset(spath)
        length = seq.get_play_length()
        tracks = m.get_editor_property("slot_anim_tracks")
        for t in tracks:
            at = t.get_editor_property("anim_track")
            segs = at.get_editor_property("anim_segments")
            for s in segs:
                s.set_editor_property("anim_start_time", 0.0)
                s.set_editor_property("anim_end_time", length)
            at.set_editor_property("anim_segments", segs)
            t.set_editor_property("anim_track", at)
        m.set_editor_property("slot_anim_tracks", tracks)
        EAL.save_asset(mpath)
        log("MONTAGE %s play_length=%.3f (sequence %.3f)" % (mpath.split("/")[-1], m.get_play_length(), length))


def main():
    only = [c for c in os.environ.get("DBD_BAKE_ONLY", "").split(",") if c]
    one = os.environ.get("DBD_BAKE_CLIP", "")
    done = 0
    baked = set()
    for ch, (folder, skel_path) in CHARS.items():
        if only and ch not in only:
            continue
        data = json.load(open("%s/%s.json" % (BAKE, ch)))
        skeleton = unreal.load_asset(skel_path)
        for asset, clip in data["clips"].items():
            if one and asset != one:
                continue
            seq, created = get_or_create(folder, asset, skeleton)
            write_clip(seq, clip, data["bones"])
            err = verify(seq, clip, data["bones"])
            EAL.save_asset(folder + "/" + asset)
            log("%s %-34s %4d frames @%d  len=%.3f  qerr=%.2e" % ("NEW" if created else "REPLACED", asset, clip["frames"], clip["fps"],
                                                                seq.get_play_length(), err))
            baked.add(folder + "/" + asset)
            done += 1
    if not one:
        fix_montages(baked)
    log("BAKED %d sequences" % done)
    with open("D:/DawnBeyondDeath/Tools/anim/_bake/_last_bake.txt", "w") as f:
        f.write("\n".join(LOG))


main()
