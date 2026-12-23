# Dawn Beyond Death — Enemy variety

**Status:** Built 2026-10-02 (planned the same day (user: "all of these ideas work for me" to *more enemy variety*). Today there are two
archetypes besides Soren: **Lurkers** (fast, fragile, stalk the edge of Auren's light, lunge when it drops) and
**Corrupts** (slow, carry a remnant of light, can be purified). Both are melee. This adds the first *ranged* enemy so
distance, cover and Light Step start to matter.

## The Spitter (a Lurker that has learned to throw)

A fully consumed Angel that cannot close the distance: it holds the dark and spits it.

| | |
|---|---|
| Looks | A Lurker, a little larger, wrapped in violet crack-light (`M_DBD_Cracks` overlay, the same material as Soren's wounds) so it reads before it acts |
| Where | Veilwood and the Cathedral only (the first region teaches the Lurker plainly), one in every nest of four or more |
| Behaviour | Same detection as a Lurker (Light-scaled). Repelled by high Light like any Lurker. Otherwise it **keeps 8–13 m away** and, every 3.2 s with a clear line, throws a **dark bolt** at where Auren stands. It never lunges |
| The bolt | A slow violet orb (8 m/s), 8 damage on touch (taken from Light, as every hit is), gone after 4 s or on hitting the world. **Pulse destroys any bolt inside its radius; Light Step passes through it** (the step already makes Auren untouchable) |
| What it asks | Keep moving; pop the bolt with Pulse when it is close; close the distance (the Spitter retreats slowly, so a Light Step is the way in) or break line of sight |
| Sounds | `Spit` (a dark pluck on release), `Bolt_Break` (when Pulse pops one) — synthesised like the rest (AUDIO.md) |
| Death line | Cause `LurkerSpit`, so the death screen uses the Lurker line |

## Built as

`ALurkerCharacter::bSpitter` (set at spawn, from the same `BP_Lurker`) + `ADBDDarkBolt` (a small actor) + one hook in
`UPulseAbility` + the nest spawner choosing one Spitter per big nest. Test: `spawn=Spitter@900` in the harness.

## Built (2026-10-02)

Spitters spawn in Veilwood (the Spore Marsh nests) and the Cathedral (two found around the Library of Names in a test). A Spitter
notices Auren from further than a Lurker (it needs to, it acts from 8-13 m). Checked headlessly: it holds range, throws a bolt every
3.2 s with a clear line, bolts hit (8 Light-damage, and a Light Step passes through), the Spit sound plays; popping bolts with Pulse
and the Spit/Bolt_Break sounds are in but only logged, not seen. Open questions for a playtest: is one bolt per 3.2 s fair when
standing still (it cost a stationary Auren about 3 % Light per second), and does a Spitter in the roots of Veilwood ever get a clear line?
