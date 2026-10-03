# Dawn Beyond Death — Audio

**Status:** Built 2026-10-02 (all four stages; see section 5). It was a plan for a game with no sound at all. It added a
complete first pass that needs no external assets: every sound is synthesised by `Tools/audio/make_audio.py`
(numpy/scipy), imported into `/Game/Audio/` by `Tools/audio/import_audio.py`, and played through one small C++ helper,
`Game/DBDAudio`. Synthesised sound is a placeholder for a composer, but a silent game cannot be judged at all.

## 0. Principles

1. **Quiet is the baseline.** The GDD is a game about silence and light. Ambience sits low; the *absence* of a layer is
   how the Cathedral and the finale feel (the Cathedral has almost no ambience, only long reverb tails).
2. **Light is audible.** The player's Light drives a warm shimmer layer on top of the region bed (more Light = more
   shimmer; near zero = the shimmer is gone and only the bed is left).
3. **Soren is a sound before he is a figure.** His cues are low and slow: a deep bell when he appears, a sub drop on
   Wrath, a crack-and-ring on a phase break.
4. **Mercy is warm, killing is dry.** Purification ends in a rising consonant chord; destroying a Corrupt is a dry
   short thud and a falling tone.
5. Nothing is required: every sound is looked up softly (a missing asset logs and is skipped), so the game runs
   without the audio folder.

## 1. Sound list

Loops are seamless (cross-faded at the seam). All files are 44.1 kHz, 16-bit, mono except music beds (stereo).

| Group | Cue | What it is | Plays |
|---|---|---|---|
| Beds | `Amb_Ash` | Low wind, sparse ember ticks, a far hollow drone | Ashen Rise, looping |
| | `Amb_Veil` | Hush, slow pad, random bell-like pings (the bioluminescence) | Veilwood |
| | `Amb_Cath` | Cold reverberant pad that breathes in and out, long gaps | Cathedral |
| | `Amb_Dawn` | Warm rising pad and wind | Breaking Dawn |
| | `Amb_Menu` | Soft cold pad | Main menu |
| | `Mus_Soren` | Pulse + tense drone, looping | While Soren's fight is active |
| Light | `Light_Shimmer` | Airy high shimmer loop; volume follows Light | All regions |
| Abilities | `Pulse` | Burst: sine sweep down + noise puff | Pulse |
| | `Beam_Loop` | Steady harmonic hum | While the Beam is held |
| | `Beam_Purify` | Rising chime cluster | A Corrupt is purified |
| | `LightStep` | Short airy whoosh | Light Step |
| | `Sanctum` | Bell + long shimmer | Sanctum planted |
| | `Unlock` | Three-note rising chime | An ability is granted |
| Auren | `Hurt` | Dull thump + short rattle | Auren takes damage |
| | `Death` | Low toll, slow decay | Auren dies |
| | `Respawn` | Rising warm chime | Auren gets up |
| | `Step` | Soft stone tap (random pitch) | Footsteps |
| | `Kneel` | Soft bell | A shrine is touched |
| | `Grace` | Gentle double chime | Grace gained |
| | `Lantern` | Flame whoosh + chime | The lantern is taken |
| Enemies | `Lurker_Lunge` | Hiss + low snap | A Lurker lunges |
| | `Lurker_Die` | Short dry crackle | A Lurker dies |
| | `Corrupt_Moan` | Slow low formant moan | A Corrupt notices Auren |
| | `Corrupt_Destroy` | Dry thud + falling tone | A Corrupt is destroyed |
| Soren | `Soren_Appear` | Deep bell | Soren appears |
| | `Soren_Strike` | Whoosh + low hit | Strike |
| | `Soren_Wrath` | Sub drop + rising ring | Wrath burst |
| | `Soren_Break` | Crack + glass ring | A phase breaks |
| Memories | `Memory_In` | Soft reverse-swell | A memory vignette starts |
| | `Memory_Out` | Soft fade chime | It ends |
| Endings | `End_Purify` | Warm rising major chord | Purification ending |
| | `End_Elim` | Low sine, slow fade | Elimination ending |
| UI | `Ui_Click`, `Ui_Hover` | Soft ticks | Menus |

## 2. How it plays

- `DBDAudio::Play(World, Cue, Location?, Volume)`: soft-loads `/Game/Audio/<Cue>`; 2D for UI/Auren/beds, a runtime
  `USoundAttenuation` (falloff 600–3500 cm) for enemies and Soren.
- A `UDBDAudioDirector` (world subsystem) owns the bed: starts the right `Amb_*` for the map, and `Light_Shimmer`,
  and per tick sets the shimmer volume from Auren's Light. It fades the bed under cutscenes and fights.
- Hooks are one-line calls at existing events (ability activation, `OnDeath`, `ExecuteRespawn`, `UnlockAbility`,
  shrine interact, lantern take, enemy attack/death, Soren's phase/appear/defeat, `ADBDCutscenePlayer::Play`, the end card).
- A master volume setting joins the existing settings menu (`UDBDGameUserSettings`), 0–100 %.

## 3. Build order

1. Generator + import pipeline + the helper + the beds and Light shimmer (the game stops being silent).
2. Auren and ability cues.
3. Enemy and Soren cues, the Soren fight loop.
4. Memory, ending and UI cues; master volume.

## 4. How to check without ears

Headless runs use `-nosound`, so verification is by log: every cue logs `Audio: <cue>` when played. The generator
prints peak, RMS and loop-seam error per file (no clipping, quiet beds, seamless seams). A real listen is the user's.

## 5. Built (2026-10-02)

All the cues (38 by 2026-10-03, with the Spitter's `Spit`/`Bolt_Break` and the wasteland's `Impact`/`Rumble`) are synthesised (`Tools/audio/make_audio.py`), imported to `/Game/Audio` (`import_audio.py`) and played through `Game/DBDAudio`.
Hooks: region bed + Light shimmer (`UDBDAudioDirector`, per map), Pulse, Beam hum loop, Light Step, Sanctum, hurt, death, respawn,
footsteps (one tap per stride), kneel, grace, ability unlock, lantern, Lurker lunge/death, Corrupt attack moan, purify, destroy, Soren
appear/strike/wrath/phase break, the Soren fight loop (the bed steps back under it), memory in/out, the ending sting on the end card,
UI clicks and a Master Volume row in Settings. Locked cutscenes duck the bed. Verified by log in headless runs (`-nosound`); **nobody has
listened to it yet**: levels, balance and taste are the user's to judge. To change a sound, edit its function in `make_audio.py`, run
it, then run the import script (hidden) - the cue names are the contract.
