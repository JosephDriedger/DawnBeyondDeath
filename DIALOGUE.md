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
| `Cath.Soren.05` | Grace 4 fires; the forms light and the Lurkers scatter | "…I did not do that." |
| `Cath.Soren.06` | Auren reaches the West Gate | "The last of it is out there. It's brighter than I remember." |

---

## 4. THE BREAKING DAWN

### 4.1 The final confrontation (Scene 18)
| Id | Trigger | Text |
|---|---|---|
| `Dawn.Soren.01` **(canon)** | The confrontation begins | "Whatever sent you back — it won't matter. Nothing here passes through." |
| `Dawn.Soren.02` | First time Auren's Light falls below 25 % in the fight | "There it is. The part of you that can't hold." |
| `Dawn.Soren.03` | Auren purifies a Corrupt in the middle of the fight | "Still. After all of this." |
| `Dawn.Soren.04` | Grace 5 (the dawn begins) | "That isn't mine." |

### 4.2 The endings (Scenes 20a / 20b)
Both endings close on **the same image**: Auren, alone, standing in the dawn. Neither ends on a line of text.

**The Passing — high Repentance (Scene 20a)**
| Id | Text |
|---|---|
| `End.Pass.01` **(canon)** | "I don't know what this is." |
| `End.Pass.02` | "It's warm." |
| `End.Pass.03` | "Auren — go on. I'll follow." |

**The Destruction — low Repentance (Scene 20b)**
| Id | Text |
|---|---|
| `End.Dest.01` | "You could have stopped." |
| `End.Dest.02` | "…so could I." |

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
