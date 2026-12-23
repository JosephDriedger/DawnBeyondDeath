# Dawn Beyond Death — Menus, Controls and Surfaces

**Status:** built 2026-10-03 (see section 6), from play-testing feedback: "why are the controls not working? There should be a menu for
controls with all the different controls, not a prompt on the screen. Also the menus look bland. The textures don't look
right at all for the levels."

---

## 1. Controls did not work (bug)

The main menu puts the viewport in UI-only input so its buttons get the keyboard. Nothing gave the keys back to the game
after New Game or Continue, so every key went to a menu that no longer existed. My harness moved Auren directly and never
went through real input, so no test saw it.

- `ADBDPlayerController::OnPossess` sets game-only input and hides the cursor: taking Auren means play.
- The harness gets real input: `newgame` (the menu's button) and `key=<Key>,<seconds>` / `mouse=<dx>,<dy>`, sent through
  Slate exactly as the keyboard and mouse are. The smoke test for every change to menus or input is: menu → New Game →
  walk with W → look with the mouse → Pulse with the left button.
- The wake-up in the crater was guarded by a `static bool` (survives between play sessions in the editor); it is now a
  story beat.

## 2. A Controls screen instead of a prompt

- The opening on-screen controls line goes.
- **Controls** is a screen in the main menu and the pause menu: every action, its keyboard/mouse keys and its gamepad
  button, in groups (Moving, Light, The world, Menus). It is generated from `IMC_Default` itself, so it can never disagree
  with the real bindings. In play, abilities not yet found are listed dimmed as "not yet found".
- Ability unlocks still name the new ability when it is given (that is story, not a prompt).

## 3. Menus that look like the game

- **One style** (`Game/DBDUIStyle`): the palette's gold for focus, warm white for text, Roboto in spaced capitals for
  headings, a shared menu button (gold bar and colour on hover and keyboard/gamepad focus, the hover sound), a shared
  translucent panel.
- **Main menu:** the world itself behind it. A live backdrop (`ADBDMenuBackdrop`) streams Ashen Rise's burning city and
  drifts a camera slowly over it; a dark gradient on the left carries a left-aligned column: the title in spaced
  capitals, a thin gold rule, the buttons (New Game, Continue, Controls, Settings, Quit).
- **Pause menu and Settings** use the same style over the dimmed game.

## 4. Surfaces that look made of something

The world is built from generated geometry with code-only materials; the ground's "paving" is a world-space grid of
lines, which reads as Unreal's missing-texture grid, and walls are flat colour. The fix is real tiling textures:

- `Tools/world/make_textures.py` (numpy) generates seamless 1024² sets - colour (greyscale, so each region still tints it)
  and normal - for **masonry** (stone blocks), **concrete** (cracked, stained, for the ruined blocks), **flagstones**
  (irregular slabs with ash in the joints, for roads and plazas), **ash ground**, **rock** and **wood**.
- `M_DBD_Structure` samples them **triplanar** in world space (no UVs needed on generated meshes) with world-space
  normals; each region slot's instance picks its texture (Stone → masonry, DarkStone → concrete, Wood → wood).
- `M_DBD_Terrain` blends ash / flagstones / rock by the same vertex colours as now, from the textures instead of noise.
- Checked by screenshot from eye height in each region, against the current ones.

## 5. Steps

1. Input fix + real-input harness verbs + test. 2. Style, Controls screen, main/pause/settings restyle, backdrop.
3. Textures and materials. 4. Survey all regions and the menus; docs.

## 6. As built (2026-10-03)

- **Input:** the reset to game input lives in `ADBDHUD::BeginPlay` (the game mode uses the engine's plain
  `APlayerController`, so a fix in `ADBDPlayerController` never ran - found by the real-input test). Verified through real
  input from the main menu: Down/Enter on New Game, W walks (footsteps), left mouse Pulses, Escape opens the pause menu,
  its Controls page opens and closes.
- **Look was inverted** for mouse and stick (legacy input scales, pitch x -2.5, and no Negate on the bindings): flipped
  once in `AAurenCharacter::Look`; measured with the harness `axis=` verb (`axis=MouseY,0.5,0.4` now looks up).
- Harness verbs for real input: `newgame`, `key=<Key>,<s>` (through Slate), `axis=<Key>,<value>,<s>` (through the
  controller and the key mappings); `log=` prints the control rotation. (`mouse=` sends Slate mouse moves, which an
  off-screen run ignores: mouse look reads raw input from a captured window.)
- Menus, Controls and Settings as planned; textures as planned (`Tools/world/make_textures.py` -> `import_textures.py`
  -> `make_materials.py`), checked from eye height in all four regions.

## 7. The HUD (2026-10-15)

The game had no on-screen status at all (the design said the world is the HUD), so a player could not tell how much Light they had, which abilities they held or how long until they could use them. Added (`Game/DBDStatusHUD`, in the menus' own type and colours):

- **Light**, top left: the one bar that is both his life and his power (he has no other health). Gold; ember from 40 % and throbbing when nearly out; a notch at 25 % (the Beam locks) and 60 % (he can no longer run); eases down when he is hit.
- **Grace** and **Repentance** under it as slim bars.
- **Abilities**: four slots with their keys (read from the real bindings), a veil that drains away as the cooldown runs, dim until he has found the ability, a gold edge when ready, the Beam veiled below 25 % Light and lit while held.
- **Soren**, top centre, only while he fights: his health and phase (I-III).
- **Pause menu**: a line of stats under *Rest* - falls, Corrupts purified and destroyed, shrines found.
- Hidden while a scene has the controls (memories, cutscenes, waking, dying). `dbd.ShowHUD 0` turns it off.

## 8. Objectives and the waymarker (2026-11-23)

The lamps, beacons and gate pillars show the way to someone who already knows to follow them; nothing said what Auren was meant to be doing, or where. Added (`Game/DBDObjectives`, authored per region as `FDBDRegionDef::Objectives`):

- **The objective**, top right: a short title and one line under it (which way, or what to look for). A new one fades in and glows gold for a moment.
- **Done by the story itself**: each objective names the beat that completes it (the Colonnade passage opening, Soren speaking at the Kneeling Grove, the Fork, the revelation at the altar). A later beat completes every earlier one, so a step taken out of order does not hold the list back. Beats are saved, so Continue shows the right objective.
- **The waymarker**: a gold diamond with the distance under it. It walks the region's `Route` about 60 m ahead of Auren rather than pointing straight at the target, so following it keeps him on the road and not against a wall; within 30 m it stands on the target itself, and fades as he arrives. Off the road it shows the way back to the road first. Off-screen or behind, it waits at the screen's edge with a chevron pointing the way.
- Hidden while a scene has the controls, while paused, and while Soren fights (his bar takes the top of the screen).
- **Settings → Objectives**: Text and Marker / Text Only / Hidden.

| Region | Objectives (done when) |
|---|---|
| Ashen Rise | Leave the crater (`Ash.PassageOpened`) → Climb to the Debris Arch (`Ash.ArchOpened`) → Pass the Gate of Ash |
| Veilwood | Follow the Lantern Road (`Veil.SorenIntervenes`) → Find the fork in the road (`Veil.Grace3`) → Reach the Root Cathedral |
| Cathedral | Walk the nave to the altar (`Cath.SorenRevelation`) → Go out by the west doors |
| Breaking Dawn | Walk the Last Road (then Soren's fight) |

Test: the harness verb `objective=<label>` logs the current objective, where the marker stands and the distance by the road.
