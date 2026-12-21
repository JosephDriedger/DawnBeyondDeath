# Dawn Beyond Death — Finale Plan (Act Four rework)

**Status:** Agreed 2026-09-30 (decisions in §8); implemented 2026-10-01 except region combat (6) and the restoration material (7). Replaces STORY.md Scenes 18–20b and DIALOGUE.md §4.
Companion to [STORY.md](STORY.md), [DIALOGUE.md](DIALOGUE.md), [WORLDS.md](WORLDS.md).

---

## 0. What changes, and why

| | Current STORY.md | This plan |
|---|---|---|
| The fight | Unwinnable. Auren's Light drains to zero; the dawn ends it. | **Winnable, in phases.** Each phase harder. Auren beats Soren. |
| Who decides the ending | The dawn (Grace), coloured by Repentance. | **Auren's choices across the whole game**, resolved after the final phase. |
| Endings | The Passing (Soren dissolves into the dawn) / The Destruction (the light consumes him). | **Purification** — Soren is restored, the brotherhood with him. **Elimination** — Auren ends him, and it is a loss. |
| The past | Echo glimpses in Veilwood and the Cathedral. | Those stay, **plus a memory cutscene between every phase**: who Soren was, in order, until he falls. |

Pillar 3 (*You Cannot Perfect Yourself*) moves from "the fight can't be won" to "the win costs something":
in Elimination, winning is the loss; in Purification, Auren can only reach Soren because of mercy he spent all game.
The dawn still breaks in both endings — it just no longer decides anything.

---

## 1. Shape of the finale

```
Enter the Breaking Dawn (Scene 17, unchanged) ── the Last Road ── Dawn Terrace
   │
   ├─ CUTSCENE  Confrontation        Soren waiting. Canon line (Dawn.Soren.01).
   ├─ PHASE 1   The Hollow           ─┐
   ├─ MEMORY 1  The Vigil Before      │  each memory plays as Soren breaks,
   ├─ PHASE 2   The Wrath             │  then the next phase begins
   ├─ MEMORY 2  The Shield            │  (no reloading; checkpoint at each
   ├─ PHASE 3   The Eclipse           │   phase start if Auren dies)
   ├─ MEMORY 3  The Refusal          ─┘
   ├─ FINAL     Soren on his knees    the last exchange
   └─ ENDING    Purification  or  Elimination   (decided by the run, §4)
```

---

## 2. Ability progression — what Auren earns on the way

Today Auren has Pulse and Beam from the first minute and nothing is ever earned. Instead, each region gives him one
ability, and that region's combat is built to teach it. The Soren fight then asks for all four.

Abilities are **given at Grace moments**, not bought — no XP, no skill points (GDD §8: "no numbers, no pick-ups").
Something helps Auren that he didn't earn, and what it gives him is a new way to fight. Optional
**strengthenings** come from purifying Corrupts (§8), so mercy also makes Auren stronger.

| Region | Ability | What it does | Given at | Combat that teaches it |
|---|---|---|---|---|
| Ashen Rise | **Pulse** | Radial burst — damages and repels everything near. Short cooldown. | Start (the resurrection) | Ash Steps and the Colonnade arena: Lurker packs |
| Ashen Rise → Veilwood | **Beam** | Held directed beam; drains Light. On a Corrupt, purifies. | Grace at the Debris Arch (Scene 5) — just before the first Corrupt | Veilwood Corrupt scenes: the purify/destroy choice |
| Veilwood | **Light Step** | A short dash through enemies, briefly untouchable. Costs a little Light. | Grace 3, the Fork | The Tangle and the Canopy Walk Guardian: Lurkers that lunge, a Corrupt that cuts off the path |
| Cathedral | **Sanctum** | Plants a pillar of light for a few seconds: holds darkness back, restores Light to Auren inside it. | Grace 4, the frozen forms waking | Library of Names / crypts: dark rooms, Light starvation, swarms |

## 3. The fight

Arena: the Dawn Terrace (already built — the 200 m ring of broken pillars at the cliff edge, WORLDS.md §4.3).
Light is the shared resource — Soren's attacks drain it, and Light low enough locks Beam (existing rule).
Each phase leans on one more of Auren's abilities.

| Phase | Soren | What it asks of the player | Tests |
|---|---|---|---|
| **1 · The Hollow** | Walks Auren down. Telegraphed **Strike** (wind-up glow, then a cut). | Keep distance, Pulse him back, punish after his strike with Beam. | Pulse, Beam |
| **2 · The Wrath** | Faster. Adds **Wrath** — an area burst with a growing dark ring — and calls **Lurkers** from the cliff edge. | Light Step out of the ring and through the Lurker line; Pulse to clear them. | + Light Step |
| **3 · The Eclipse** | The sky darkens; his presence drains Light continuously. He **extinguishes the pillar-lights** around the ring one by one. | Survive on Sanctum: plant light to stand in, relight pillars with Beam, fight from the light. | + Sanctum |

- Each phase ends at a health threshold (Soren cannot die mid-phase — he staggers, the memory plays, he rises).
- Auren dying mid-fight restarts **the current phase**, not the whole fight.
- Difficulty steps: Soren's speed, strike cadence and drain rate rise per phase; tuned after playtesting.

---

## 4. Memories — who Soren was

Three new memory cutscenes play between phases, plus the existing Echoes earlier in the game set them up.
Same visual language as the Echoes (translucent figures, desaturated), but these are full cutscenes with camera cuts.
Soren speaks in them; Auren stays silent (DIALOGUE.md §0.1).

| # | Title | What we see | Soren (as he was) — draft |
|---|---|---|---|
| 1 | **The Vigil Before** | Two Angels on a wall at night, keeping watch over a lit city. Soren hands Auren the lantern. | *"Your turn. I'll stay, though. I always stay."* |
| 2 | **The Shield** | A battle in the light. Soren steps in front of a blow meant for Auren and takes it. | *"Get up. I've got you. I've always got you."* |
| 3 | **The Refusal** | Soren, dying, at the Passing Door (Cathedral M2). Auren reaches for him; he steps back from the door. | *"Not yet. I'm not done keeping you safe."* |

The point of the order: he was good, he was Auren's protector, and **he refused death out of love, not malice** — which is what makes both endings land.

---

## 5. Which ending — "the choices the player made"

**Problem found while planning:** the game's Repentance value doesn't measure mercy today. It goes **up** when you
purify a Corrupt, **up** when you die, **up** in dark zones, and **down** when you destroy a Corrupt or pray at a shrine.
High Repentance currently means the *good* ending — so dying a lot pushes toward it, and praying pushes away from it.

**Decided:** track mercy directly — count Corrupts **purified** vs **destroyed** (saved with the run). The ending is
Purification if Auren purified more than he destroyed, or destroyed none (added 2026-10-02: a run that never harmed a Corrupt is not given the loss ending). Repentance keeps its job as the world-state "weight"
(fog, canopy, MPC) and stops deciding the ending.

---

## 6. Endings

Both begin the same way: Soren on his knees in the ring, the last exchange, the first light at the cliff.

### Purification — *the brotherhood restored*
Auren raises the Beam. It does not cut — it reaches. The darkness burns off Soren from the chest outward, his armour
bleeding from violet to white-gold (the same restoration every purified Corrupt shows). He looks up and *knows* him.
- Soren: *"…Auren. You came back for me. Even after all of it."*
- The dawn breaks over both of them. The freed Corrupts along the Last Road stand in the light.
- Final image: **two figures** at the cliff edge — the image from Memory 1, made real.

### Elimination — *the cost of winning*
Auren raises Pulse. Soren doesn't fight it.
- Soren: *"I kept you safe as long as I could."*
- He comes apart into dark particles. For one beat, as he goes, the translucent Soren from the memories stands where he was, then is gone.
- The dawn breaks. Auren stands alone, holding the lantern from the Vigil.
- Final image: **one figure** at the cliff edge — the same framing as Purification, half of it empty.

---

## 7. What has to be built

| Area | Work | Exists today |
|---|---|---|
| Abilities | Unlock state saved with the run; Beam locked until the Debris Arch Grace; new **Light Step** (dash) and **Sanctum** (light pillar) abilities, input actions and VFX; Grace events grant them | Pulse + Beam, always available; Grace events restore Light only |
| Combat | Region encounters rebuilt around each new ability (Tangle, Canopy Walk Guardian, Library/crypts) | Lurker nests and Corrupt scenes, placed but not tuned to an ability |
| Boss AI | Phase state machine, telegraphed Strike/Wrath, Lurker calls, pillar extinguishing, Light drain aura, per-phase tuning | `ASorenCharacter` has phases, HP threshold, Strike/Wrath anims and damage hooks — no movement/attack AI |
| Arena | Light pillars (shrine-like, can be put out / relit), phase checkpoints | Dawn Terrace geometry |
| Cutscenes | A small sequence player: camera shots, actor poses/moves, subtitle lines, timings — authored in C++ data like the region defs | `UDBDStoryDirector::CutTo` (one fixed shot) |
| Memories | Two-figure scenes with real poses and a past setting | `ADBDMemoryEchoScene` (walk-and-fade only) |
| Animation | New Soren/Auren clips via `Tools/anim`: hand off lantern, shield/take a blow, step back, kneel-and-look-up, embrace/stand together | Soren: idle, walk, run, watch, strike, wrath, kneel, finishing |
| Restoration | In-game violet → white-gold material blend (Soren, and finally Corrupts too) | Concept-art only (Blender) |
| Choices | Purified/destroyed counts in the save; ending selection | Repentance only (see §5) |
| Writing | New DIALOGUE.md lines for phases, memories, endings | DIALOGUE.md §4 |
| Boss health | Light cracking through Soren's darkness as he weakens (material parameter driven by health) | — |

**Progress:** (1) abilities, (2) choices tracking, (3) the boss fight, (4) the cutscene player and (5) the memories and
both endings are done and have been played through headlessly (screenshots of every act). Still open: (6) region combat
retuned around the abilities. (7) is done: the restoration look (Soren turns gold in Purification) and the health glow, now a
branching network of gold cracks (`M_DBD_Cracks`, Voronoi edges in UV space) that widens as he weakens.

**Combat measurement (2026-10-01).** The test harness has a scripted defender (`bot=<seconds>`, `unlock=beam|lightstep|sanctum`)
that stands still, Pulses what comes within 5 m and Beams Corrupts, and reports damage taken, kills and Light. First
findings: Lurkers only notice Auren inside a Light-scaled range (435 cm at his starting Light), so most nests do not
engage until he is nearly on top of them; and Pulse was free, so a Pulse-only defender took **0 damage** from a nest of
four for a minute. Pulse now costs 1.2 % of max Light (never the last 2 %). Not yet measured: Corrupt encounters (the
Beam did not connect in Veilwood's roots) and an ability-by-ability teaching pass (Light Step in the Canopy Walk, Sanctum in
the dark rooms), which still wants real playtesting.

**Combat measurement, second pass (2026-10-02).** The scripted defender placed in the middle of a nest (Colonnade x2, the Cathedral's Library) for 70 s Pulsed 520-730 times, killed 2-3 Lurkers, saw 5-6 and took **0 damage** each time; Light fell from about 0.3 to 0.1-0.18. So with Pulse alone the Lurkers are not a threat to Health, only to Light, and a human who does not spam Pulse will see even less. Whether that is too easy cannot be judged headlessly: the Lurkers' lunge rarely lands against a stationary Pulse-er. Worth a real playtest before any retune. Also checked: three-minute soaks of Ashen Rise, Veilwood and the Cathedral (no crashes or errors), far respawn, Continue from a Cathedral save, and chained region travel.

**The fight, measured with a scripted duelist (2026-10-02).** `botduel=<seconds>` (test harness) keeps 3-5 m from Soren, Pulses, Beams when it has Light and Light Steps when he closes in. Findings, none conclusive because the script is not a player: (1) Pulse costs 1.2 % Light and does 20 x Light damage, so at 0.2 Light a Pulse does about 4; a 300-HP phase needs roughly 75 of them. (2) The Beam burns about 8 % Light per second (30 damage per second), so a phase of Beam is most of a full bar. (3) Phases 1 and 2 have no pillars (they appear in phase 3) and Soren only drains Light in phase 3, so within phases 1-2 nothing in the arena refills Light; Auren arrives at the fight with whatever Light he walked in with (0.17-0.2 in a test that teleported past the Dawn road) and respawns at 0.2-0.3, 129 m from Soren. Whether a human can win phase 1 on the Light he brings is the biggest open question about the fight: if it feels unwinnable, give phases 1-2 a refill (lit pillars from the start, or Sanctum earlier), raise the Pulse damage, or cut the Beam drain. The duelist's Beam did not connect (aim is yaw only), so its damage numbers are low.

**What came out of the duel (2026-10-02).** (1) *Corrected the same day:* the duel logs showed Auren's Health stuck at 30 after a death and I took it for a bug and added healing. It was not: Auren's hits cost **Light** only (`AAurenCharacter::ApplyDamage`), he dies when Light runs out, and the inherited Health value is unused for him - exactly as GDD 7.1 says (Light is the one vital resource). The healing code was removed again. Every duel death was Light running out. (2) The ring of pillar-lights now stands from phase 1 (lit holy ground to fall back to and recharge on; the duelist went from 0.4 to 0.85 Light in about 16 s standing in one); in phase 3 Soren still puts them out one by one.

**Duelist again, with the Beam aimed (yaw and pitch) and pillars to recharge on:** each burst from a full bar (about 6 s of Beam) took 45-75 off Soren's 900 before Light ran low and it fell back to a pillar; refilling from about 0.4 to 0.85 took 16 s. So one phase (300) is roughly four to six bursts, around two minutes if nothing goes wrong, and the script still died seven times in 400 s (Light reaching 0 while walking to a pillar, and Strikes). That is long but not impossible; a human who times Pulses and uses Light Step should do better. The Beam seems to deal well under its 30 per second (it scales with Light like Pulse). If the fight is too long in play, raise Beam/Pulse damage first.

**Made harder (2026-10-17):** the whole fight took the scripted player two minutes with no falls, so Soren now has 2700 health (900 a phase), strikes a little faster (2.4 s / 2.0 s in phases 1 / 2), and in phase 3 drains 2 % a second and puts out a pillar every 14 s (the Beam relights one in 1.2 s). The script now kites him outside his strike and Wrath, Pulses Lurkers, holds a pillar in phase 3 and steps out of strikes; it needed about eight minutes and two falls to win. Phase 3 is the hard part: with a pillar put out every 8 s it never won (22 falls in 15 minutes).

**Phase 3 kept the bot out of holy ground (2026-10-24).** The script's 5-14 falls came from pillars lost while Auren was in transit (Soren put out the one nearest him wherever he was, and the next was 50 m on, under the drain) and from the break between phases giving no Light back (one went into phase 3 at 46 %). Now he only puts out a pillar within 8 m of Auren (`PillarReach`) and Auren rises into each new phase with at least 80 % Light (`PhaseBreakLight`). Solo at 1080p, the same script, 420 s of bot time each: the old rules won 1 of 3 (2 falls; the others fell 4 times with no win), the new rules 3 of 3 with one fall each, about 2.3 minutes into phase 3. `dbd.SorenOldRules 1` brings the old fight back for comparing. (A test bot that relit pillars from 8 m instead of 4.5 m did far worse under both rules - 13 falls in 10 minutes, no win - since it stands in the open to do it; the range stays 4.5 m.)

**The test bot could not relight a pillar (2026-12-21).** A full playthrough fell five times running in phase 3 with
Soren at 20-54 of 2700. The fault was the bot, not the fight: it aimed the Beam at a dark pillar's foot (40 cm up), and
the Beam - along the camera, from Auren's hip - went into the ground short of it from any nearer than about 4 m. The
pillar never lit, the bot stood beaming it until its Light was gone, and once under 25 % it could not fire the Beam at
all and stood pressing it. Tested with the real right mouse button and the view on the column (`pillar=out,<m>` puts out
the nearest pillar and stands Auren that far off, looking at it; `DBDPillar: ... lit again` is logged): it relights from
1.5, 3, 6 and 10 m in 1.2 s, so a player who looks at the column is fine. The bot now aims at the column 2.5 m up,
relights from up to 10 m, only tries with Light above the Beam's floor, and steps outside the Wrath ring while it grows.
Solo at 1080p: three wins in three (two that skip to phase 3, falls 0 and 1; one whole fight, 4.6 minutes, no fall),
phase 3 taking 80 s to 4 minutes. **Every earlier measurement of phase 3 above was made by a bot that mostly could not
relight**, including the 2026-10-17 change that made the fight harder and the note that relighting from 8 m was worse
(it was aiming at the foot). The fight is unchanged; whether it is now too easy is for a person playing it to judge.

Where it lives: `ASorenCharacter` runs the fight; `ADBDFinaleDirector` (Game/DBDFinale.cpp) holds the scripts for
the three memories, the break scenes and both endings, and listens to `OnPhaseBroken` / `OnSorenDefeated`;
`ADBDCutscenePlayer` plays any `FDBDCutsceneDef` (acts of shots, figures, props, timed actions, lines, grade, fades):
playback and camera in Game/DBDCutscene.cpp, what stands on the stage (figures, props, beam, motes) in
Game/DBDCutsceneStage.cpp. Memories play on a stage 600 m above the terrace with translucent figures. The ending is
`UDBDGameInstance::IsMercifulRun()`, then the end card, then the Main Menu.

**Staging on uneven ground (2026-10-03).** The break scenes and endings are staged where Soren falls, and the arena has a
raised floor 1.5 m high. Standing on it, Soren had Auren's mark below the rim and the authored shots looked over the edge
at nothing. Now `StageYawTowardAuren` turns the stage (15 degree steps from "toward Auren") until Auren's mark is on
Soren's level, and the cutscene camera keeps itself above the ground and in front of anything (a pillar) between it and
the figures it looks at (`ADBDCutscenePlayer::KeepInView`). Verified on both endings by the real route
(`bossdmg=0.34` every 5 s), with `act=` now logging the camera's distance to both.

Animation: no new clips were authored. The memories reuse Soren Watch/Strike/Kneel and Auren Pulse/Beam/Death/Kneel;
the lantern hand-off, the shield, Soren stepping back, the embrace and standing together are staged with walking, facing,
a held lantern prop and camera cuts. Real clips for those (Tools/anim) would lift the memories most.

Suggested order: (1) ability unlock system + Light Step and Sanctum, (2) choices tracking + ending selection,
(3) boss AI + arena, playable without cutscenes, (4) cutscene player, (5) memories + endings,
(6) region combat retuned around the abilities, (7) restoration material + animation polish.

---

## 8. Decisions (2026-09-30)

1. **Combat and progression:** abilities are unlocked over the game, and each region's combat teaches its ability (§2).
2. **How abilities are earned:** given at Grace moments. No XP or points — GDD §8 stands.
3. **Strengthening:** mercy strengthens them — each purified Corrupt makes Auren a little stronger (exact effects tuned in build).
4. **Ending:** automatic from the run — purified more than destroyed → Purification, otherwise Elimination. No final button.
5. **Boss health:** shown on Soren himself — light cracks through his darkness as he weakens. No health bar.

Still open: the drafted lines in §4 and §6 are placeholders for tone, and concept art of the memories and the two final images can be rendered before those scenes are built.
