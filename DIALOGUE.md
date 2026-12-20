# Dawn Beyond Death — Dialogue & Subtitle Script

**All dialogue is text.** There are no voice actors and no AI voices. Soren's lines appear as subtitles; everything else
in the game is carried by image, animation and sound design. This keeps to GDD §8 (no logs, no collectible notes, no
exposition dumps) and STORY.md (Soren is sparse, personal, certain — until the Cathedral).

Lines marked **(canon)** are quoted from STORY.md and must not change without changing the story document. Everything
else is new material written to fit the world plan in [WORLDS.md](WORLDS.md).

---

## 0. Rules

### 0.1 Who speaks
| Speaker | Rule |
|---|---|
| **Auren** | Silent. He never speaks, and never has a subtitle. His reactions are animation only. |
| **Soren** | The only spoken voice. Measured, certain, unhurried; speaks as someone thinking, never a villain's monologue. Never threatens. Never shouts. |
| **Corrupts** | No words. A held breath, a sound like a name half-remembered — rendered as a *sound cue only*, never as text. |
| **Lurkers** | No words. |
| **Echoes** | Silent images (STORY.md Scenes 8, 13). Mouths move; there is no subtitle. The player reads faces, not captions. |

### 0.2 Presentation
- Subtitles only for Soren, lower-third, centred, one line at a time (two at most). Serif type, warm-white on a soft dark band.
  The one exception is the narration (the death screen's voice), twice in a game, about Light (§5.4).
- Pace: line holds for `0.35 s + 0.055 s × characters`, minimum 2.0 s. Lines never appear while Auren is in combat.
- Soren speaks **in the world** — from a ridge, a doorway, the far end of a hall — never as a floating head or a cutscene.
  Every line has a *place* (WORLDS.md) and a *trigger* below.
- Fully skippable is not needed: lines are short and never gate movement, except the Cathedral revelation (§3), which
  Auren *chooses* to stand still for.
- The player never sees a line twice by dying; death-repeat lines shorten (§5.3).

### 0.3 Data format (for the code stage)
Each line is a row in a `UDataTable` (`FDBDDialogueLine`):

| Field | Meaning |
|---|---|
| `Id` | e.g. `Veil.Soren.02` |
| `Text` | the subtitle |
| `Region` / `Trigger` | where it fires (a tag placed in the level) |
| `MinRepentance` / `MaxRepentance` | optional gate (used for the endings) |
| `Priority` | so a death or Grace event can interrupt |
| `Once` | never repeat |

---

## 1. ASHEN RISE — Soren watches (STORY.md Scene 3)

Soren says **nothing** in Ashen Rise. He is a shape on a distant ridge. The absence is the point: the player must
feel watched before they hear him.

| Id | Trigger | Text |
|---|---|---|
| — | Scene 3 | *(no line)* |
| `Ash.Soren.01` | Optional. Auren stands still for 20 s at the Fallen Colossus | *(no line — he turns and is gone)* |

---

## 2. VEILWOOD

### 2.1 Soren intervenes (STORY.md Scene 9)
| Id | Trigger | Text |
|---|---|---|
| `Veil.Soren.01` **(canon)** | The first Corrupt Auren does not destroy (or cannot) — Soren steps out of the dark beside it | "He can't be reached. Not anymore. Neither could you." |

### 2.2 Later in the forest (new)
Soren is heard *between* the trees, never seen in full. One line per ten minutes of play at most.

| Id | Trigger | Text |
|---|---|---|
| `Veil.Soren.02` | After the first purification | "You spend your light on them. It doesn't come back." |
| `Veil.Soren.03` | Auren destroys a Corrupt within Soren's line of sight | "That one was quicker. Do you feel it?" |
| `Veil.Soren.04` | Standing in the bioluminescent glade (Grace site) | "I used to stand where the light was. It never once asked what it cost." |
| `Veil.Soren.05` | Death #3 in this region | "You keep coming back to the same place. So did I." |
| `Veil.Soren.06` | Leaving Veilwood at low Repentance | "You've left a trail. Follow it, if you want to see what you are." |
| `Veil.Soren.07` | Leaving Veilwood at high Repentance | "You carried them. Why?" |

**Added for the thread of Soren's past ([SOREN.md](SOREN.md)):**

| Id | Trigger | Text |
|---|---|---|
| `Veil.Soren.08` | Walking north from the Kneeling Grove | "I held one like that once. It was lighter than it looked." |

### 2.3 Purification captions
Each Corrupt purification (the armour turning from violet to gold — WORLDS.md, *Restoration*) is silent. On the
**first** purification only, one fading caption appears at the Corrupt's location:

| Id | Text |
|---|---|
| `Veil.Restore.01` | *"…thank you."* — it does not speak; the caption is the sound of the wind through its wings |

After that first time the moment is wordless.

---

## 3. CATHEDRAL OF SILENCE

### 3.1 Enter (STORY.md Scene 12)
No dialogue. The building is silent on purpose.

### 3.2 The Echoes (Scene 13)
The three Echoes are **silent images** (Auren and Soren speaking together; Auren reaching, Soren turning away; Soren's
hand at Auren's chest). No subtitles.

### 3.3 The revelation (Scene 14) — all **canon**
Fires at the Altar after Echo 3. Soren was already there. He looks at the frozen forms, not at Auren.

| Id | Beat | Text |
|---|---|---|
| `Cath.Soren.01` | Looking at the forms | "You didn't fail trying to save me. You failed because you thought you could." |
| `Cath.Soren.02` | After a pause | "The resurrection — it wasn't earned. You know that. Something sent you back. Not because you deserved it." |
| `Cath.Soren.03` | He finally looks at Auren | "I refused to pass through. They couldn't." |
| `Cath.Soren.04` | Gestures at the forms | "You came back. None of it follows any rule I can find." |

Delivery: measured, unsettled — for the first time he does not have the answer.

### 3.4 Aftermath (new, optional)
| Id | Trigger | Text |
|---|---|---|
| `Cath.Soren.07` | At the two plinths in the nave, after the revelation (it was at the Chapter House, before he had spoken at all; STORYPATH.md 1.2) | "You kept watch. I remember. I wish I had been worth it." |
| `Cath.Soren.05` | Grace 4 fires; the forms light and the Lurkers scatter | "…I did not do that." |
| `Cath.Soren.06` | Auren reaches the West Gate | "The last of it is out there. It's brighter than I remember." |

---

## 4. THE BREAKING DAWN

Rewritten for the finale in [FINALE.md](FINALE.md): a winnable three-phase fight, a memory between phases, two endings.
Soren speaks in the memories as he *was* (§0.1 still holds: Auren never speaks). Memory lines are part of full cutscenes
with the camera locked; everything else is a normal subtitle.

### 4.1 The fight
| Id | Trigger | Text |
|---|---|---|
| `Dawn.Soren.01` **(canon)** | The confrontation begins | "Whatever sent you back — it won't matter. Nothing here passes through." |
| `Dawn.Break.1` | Soren breaks after phase 1, on his knees | "You still fight the way I taught you." |
| `Dawn.Break.2` | Soren breaks after phase 2 | "I took every blow meant for you. Every one." |
| `Dawn.Break.3` | Soren is defeated | "I couldn't go. Not while you were still out here." |

*(Dawn.Soren.02-04 from the old script are kept in code but no longer fire.)*

### 4.2 The memories — Soren before the fall
| # | Memory | Id | Text |
|---|---|---|---|
| 1 | **The Vigil Before** (night, two Angels on a wall above a lit city) | `Mem.Vigil.01` | "Look at them. Every light down there is someone who gets to sleep." |
| | | `Mem.Vigil.02` *(as he hands Auren the lantern)* | "Your turn. I'll stay, though. I always stay." |
| 2 | **The Shield** (a battle in the light; Soren steps between Auren and the blow) | `Mem.Shield.01` | "Behind me." |
| | | `Mem.Shield.02` | "Get up. I've got you. I've always got you." |
| 3 | **The Refusal** (Soren, dying, before the Passing Door) | `Mem.Refusal.01` | "It's all right. It doesn't hurt." |
| | | `Mem.Refusal.02` *(he stands and walks away from the door)* | "Not yet. I'm not done keeping you safe." |

### 4.3 The endings
Chosen by the run: Corrupts purified more than destroyed -> **Purification**, otherwise **Elimination**.
Both open on Soren on his knees (`Dawn.Soren.05`: "I'm tired, Auren. I've kept watch so long.") and close on the same
framing at the cliff edge, facing the sunrise: two figures, or one and the space beside him. Then the title card.

| Ending | Id | Text |
|---|---|---|
| **Purification** | `End.Pure.01` | "I don't know what this is." |
| | `End.Pure.02` | "It's warm." |
| | `End.Pure.03` | "…Auren. You came back for me. Even after all of it." |
| **Elimination** | `End.Elim.01` | "I kept you safe as long as I could." |
| | `End.Elim.02` *(the Soren of the memories, for one beat)* | "Keep the lantern lit." |

---

## 5. DEATH

Death is revelation, not punishment (Design Pillar 1). The **death screen** is three beats: a black frame, one line
(the cause of death, written as a fact about the world — not about the player), then the Echo spawning.

### 5.1 Cause-of-death lines
| Cause (`EDeathCause`) | Line |
|---|---|
| Lurker | "The dark was hungry, and he was the only light left." |
| Corrupt | "It remembered being an angel too late." |
| Light depleted | "The last of the light went out on its own." |
| Fall | "The world did not catch him." |
| Soren | "He was not stopped. He chose to stop." |
| Unknown / environment | "It did not matter how." |

### 5.2 Echo (the world remembers)
No text. The Echo replays what Auren did, silently.

### 5.3 Repeat-death compression
- Deaths 1–3: full death screen.
- Death 4+: the line fades in over the respawn, no black frame.
- Never a "You Died" banner. Never a counter.

### 5.4 What Light is (the narration, once each)
Two lines in the death screen's voice, in the subtitle band, each shown once (added 2026-10-04: a player who walked
the road and never stopped at a shrine ran out of Light, and woke at the start to run out again).

| When | Line |
|---|---|
| The first time a shrine's glow fills him (in Ashen Rise: as he wakes) | "Where a shrine still burns, his light comes back to him." |
| The first time his Light falls below a quarter | "His light is failing. A shrine would give it back." |
| The first time Soren's drain touches him (phase 3) | "He is taking your light. The pillars still burn - stand in one." |
| The first time Soren puts a pillar out | "He put one out. Turn your light on it and it will burn again." |

---

## 6. UI STRINGS (kept deliberately minimal — the world is the HUD)

| Where | Text |
|---|---|
| Pause | "Rest" · "Resume" · "Settings" · "Leave" |
| Interact prompt (shrine) | "Kneel" |
| Interact prompt (echo) | "Remember" |
| Interact prompt (grace point) | *(none — Grace is never prompted)* |
| Load screen tips | *(none)* |
| Title | "DAWN BEYOND DEATH" — subtitle "You will not be the first to fall." (final line TBD with GDD) |

---

## 7. Writing checklist for new lines
1. Would Soren say it *quietly*? If it needs a shout, cut it.
2. Does it say something about him, not about Auren's weakness?
3. Is the truth in it *already shown* by the world? If not, add it to the world, not the line.
4. Can the line be removed without the scene losing its meaning? If yes, it is decoration — cut it.
5. Under 90 characters, one breath.
