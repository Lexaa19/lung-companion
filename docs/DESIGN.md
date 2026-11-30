# Lung Companion: Breathing Coach design

A small touchscreen device that guides people through breathing exercises used
in pulmonary rehabilitation, with a calm animated circle that grows while you
breathe in and shrinks while you breathe out.

> **Not a medical device.** The app guides practice of breathing techniques. It
> does not diagnose, monitor or treat anything. Every timing is adjustable,
> because a doctor or respiratory therapist may prescribe different values.

---

## 1. Goals

| Goal | What it means for the design |
|---|---|
| Calm | Dark, soft colors; slow, smooth animations; no flashing, no sounds needed |
| Readable by everyone | Large text (≥ 20 px for instructions), high contrast, big touch targets (≥ 48 × 48 px) |
| Usable while short of breath | Starting a session takes at most 2 taps; no typing |
| Honest | A short disclaimer on the About screen; all timings visible and editable |

**Target screen:** 320 × 480 px, portrait (the simulator window size, also a common 3.5" display).

---

## 2. Screens and navigation

```
          ┌──────────┐   tap exercise   ┌──────────┐   Start   ┌──────────┐  finished  ┌──────────┐
 power ──►│  HOME    │ ───────────────► │  SETUP   │ ────────► │ SESSION  │ ─────────► │ SUMMARY  │
 on       │          │ ◄─────────────── │          │ ◄──────── │          │            │          │
          └──────────┘       Back       └──────────┘   Stop    └──────────┘            └────┬─────┘
               │  ⓘ                                                                         │ Done
               ▼                                                                            │
          ┌──────────┐                                                                      │
          │  ABOUT   │                          HOME  ◄─────────────────────────────────────┘
          └──────────┘
```

Use a slide animation when moving forward (to the left) and back (to the right),
and a fade into the SESSION screen.

---

### 2.1 HOME

```
┌────────────────────────────────┐
│  Lung Companion            ⓘ   │  title 28 px · info icon → ABOUT
│  Breathing coach               │  subtitle 16 px, muted
│                                │
│  ┌──────────────────────────┐  │
│  │ ● Pursed-lip breathing   │  │  exercise card (tap → SETUP)
│  │   For breathlessness  2:4│  │    name 20 px · purpose 14 px · timing chip
│  └──────────────────────────┘  │
│  ┌──────────────────────────┐  │
│  │ ● Belly breathing        │  │
│  │   Stronger diaphragm  4:6│  │
│  └──────────────────────────┘  │
│  ┌──────────────────────────┐  │
│  │ ● Box breathing          │  │
│  │   Calm and focus  4·4·4·4│  │
│  └──────────────────────────┘  │
│                                │
│  This week: 5 sessions  ▂▃▅▂▆  │  small stats row (later milestone)
└────────────────────────────────┘
```

- The cards sit in a **vertical flex column** with 12 px gaps, scrollable if more exercises are added.
- Each card is one reusable **component** with: color dot, name, purpose, timing chip.
- The dot color is the exercise's accent color (see section 4).

### 2.2 SETUP (exercise details)

```
┌────────────────────────────────┐
│  ←  Pursed-lip breathing       │  back arrow → HOME
│                                │
│  How to do it                  │  section title 18 px
│  1. Relax your neck and        │  numbered steps 16 px,
│     shoulders.                 │  scrollable if long
│  2. Breathe in through your    │
│     nose.                      │
│  3. Purse your lips as if to   │
│     whistle and breathe out    │
│     slowly.                    │
│                                │
│  Breathe in    [ − ]  2 s [ + ]│  steppers, 1-10 s
│  Hold          [ − ]  0 s [ + ]│  0 = phase skipped
│  Breathe out   [ − ]  4 s [ + ]│
│  Rounds        [ − ] 10   [ + ]│  1-30
│                                │
│  ┌──────────────────────────┐  │
│  │          START           │  │  primary button, 56 px high
│  └──────────────────────────┘  │
└────────────────────────────────┘
```

- Changing a value updates the exercise settings immediately.
- "Hold" rows show only for exercises that use holds (box breathing).

### 2.3 SESSION (the main screen)

```
┌────────────────────────────────┐
│  Pursed-lip         Round 3/10 │  16 px, muted
│                                │
│                                │
│          ╭────────╮            │
│        ╭            ╮          │  breathing circle:
│       │   Breathe    │         │    grows   120 → 240 px while breathing in
│       │     in       │         │    stays still during holds
│       │      2       │         │    shrinks 240 → 120 px while breathing out
│        ╰            ╯          │  phase word 28 px · countdown 48 px
│          ╰────────╯            │
│                                │
│   through your nose            │  hint 16 px, changes per phase
│                                │
│  ▓▓▓▓▓▓▓▓▓░░░░░░░░░░░░░░░░░░░  │  session progress bar
│                                │
│   [ ❚❚ Pause ]    [ ■ Stop ]   │  two buttons, 48 px high
└────────────────────────────────┘
```

**Phases and what changes:**

| Phase | Circle | Circle color | Phase word | Hint |
|---|---|---|---|---|
| Get ready (3 s, once) | small, still | muted | "Get ready" | "Sit comfortably" |
| Breathe in | grows (ease-in-out) | Inhale color | "Breathe in" | per exercise, e.g. "through your nose" |
| Hold (after in) | still, big | Hold color | "Hold" | "keep your shoulders relaxed" |
| Breathe out | shrinks (ease-in-out) | Exhale color | "Breathe out" | per exercise, e.g. "slowly, through pursed lips" |
| Hold (after out) | still, small | Hold color | "Hold" | "" |
| Paused | stops where it is, 50% opacity | unchanged | "Paused" | "Tap Resume to continue" |

- The countdown number shows whole seconds left in the current phase.
- The progress bar shows rounds completed out of total.
- **Pause** toggles to **Resume** (the button text and icon change).
- **Stop** asks nothing and goes back to SETUP. Fast is kinder than a confirmation dialog here.

### 2.4 SUMMARY

```
┌────────────────────────────────┐
│                                │
│           Well done            │  28 px
│                                │
│     10 rounds · 1 min 00 s     │  20 px
│                                │
│   How do you feel now?         │  16 px
│   ┌──────┐┌──────┐┌──────┐     │  three big choice buttons
│   │Better││ Same ││Worse │     │  (selected one is filled)
│   └──────┘└──────┘└──────┘     │
│                                │
│  ┌──────────────────────────┐  │
│  │           DONE           │  │  → HOME
│  └──────────────────────────┘  │
└────────────────────────────────┘
```

If the person picks **Worse**, show a gentle line: "Rest, and contact your
healthcare provider if your breathing doesn't improve."

### 2.5 ABOUT

Title, version, one paragraph explaining what the app does, the disclaimer from
the top of this document, and a Back button.

---

## 3. Exercises (default values, all editable)

| Exercise | In | Hold | Out | Hold | Rounds | Hint while in | Hint while out | Accent |
|---|---|---|---|---|---|---|---|---|
| Pursed-lip breathing | 2 s | 0 | 4 s | 0 | 10 | through your nose | slowly, through pursed lips | Teal |
| Belly (diaphragmatic) breathing | 4 s | 0 | 6 s | 0 | 8 | let your belly rise | let your belly fall | Blue |
| Box breathing | 4 s | 4 s | 4 s | 4 s | 6 | through your nose | slowly and evenly | Violet |

Steps shown on the SETUP screen:

**Pursed-lip breathing**
1. Relax your neck and shoulders.
2. Breathe in through your nose.
3. Purse your lips as if you were going to whistle.
4. Breathe out slowly through your lips, twice as long as you breathed in.

**Belly (diaphragmatic) breathing**
1. Sit or lie down comfortably.
2. Put one hand on your chest and one on your belly.
3. Breathe in through your nose so your belly rises and your chest stays still.
4. Breathe out slowly and feel your belly fall.

**Box breathing**
1. Breathe in through your nose.
2. Hold your breath gently.
3. Breathe out slowly.
4. Hold again, then repeat.

---

## 4. Visual style

### Colors

| Name | Hex | Used for |
|---|---|---|
| Background | `#0F1A2B` | every screen |
| Surface | `#18263D` | cards, buttons (secondary) |
| Surface pressed | `#22345A` | pressed state |
| Text | `#F2F5FA` | main text |
| Text muted | `#93A1B8` | subtitles, hints, round counter |
| Primary | `#4FC3C9` | primary buttons, progress bar |
| Inhale | `#4FC3C9` (teal) | circle while breathing in |
| Hold | `#B39DDB` (lavender) | circle while holding |
| Exhale | `#7FD99B` (soft green) | circle while breathing out |
| Belly accent | `#64A8F0` | exercise dot |
| Box accent | `#B39DDB` | exercise dot |
| Warning text | `#F2B66D` | the "Worse" message |

Color changes on the circle should fade over about 300 ms instead of jumping.

### Typography (Montserrat, built into LVGL)

| Role | Size |
|---|---|
| Countdown number | 48 |
| Screen title, phase word | 28 |
| Card title, summary line | 20 |
| Section title | 18 |
| Body, hints, steps | 16 |
| Small labels (timing chip) | 14 |

### Shapes and spacing

| Element | Value |
|---|---|
| Screen padding | 16 px |
| Gap between items | 12 px |
| Card / button corner radius | 16 px |
| Primary button height | 56 px |
| Secondary button height | 48 px |
| Circle | fully round (radius = circle), 120 → 240 px |
| Circle glow | soft shadow in the phase color, width ~ 30 px, 40% opacity |

---

## 5. Behavior (the logic you write in C)

### Session states

```
          Start                 last round done
  IDLE ─────────► RUNNING ───────────────────────► FINISHED ──► SUMMARY screen
                   │   ▲
             Pause │   │ Resume
                   ▼   │
                  PAUSED
   Stop (from RUNNING or PAUSED) ──► back to SETUP
```

### Phase loop inside RUNNING

```
GET READY (once) → IN → HOLD-IN* → OUT → HOLD-OUT* → (next round) → IN …
                                  * skipped when its time is 0
```

At the start of each phase:
1. Set the phase word, the hint and the circle color.
2. Start the circle animation for that phase (grow, shrink or stay).
3. Restart the 1-second countdown.

When the last phase of the last round ends, go to FINISHED.

### Data the app keeps

| Data | Example | Notes |
|---|---|---|
| List of exercises | name, purpose, steps, in/hold/out/hold seconds, rounds, hints, accent color | an array of structs; the SETUP screen edits one of them |
| Current session | which exercise, current round, current phase, seconds left, state | one struct |
| Sessions this week | 5 | later milestone; in RAM on the PC, saved to flash on a real device |

### Code organization (suggested)

One `.c` file per job keeps the code easy to find. Every new `.c` file must also
be added to `APP_SOURCES` in `CMakeLists.txt`.

| File | Job |
|---|---|
| `src/app/app.c` | `app_init()`: set up the theme, load HOME |
| `src/app/ui_theme.c/.h` | All colors, fonts and `static lv_style_t` styles in one place |
| `src/app/ui_widgets.c/.h` | Reusable builders, e.g. `ui_exercise_card_create(parent, exercise)`, `ui_stepper_create(...)`, `ui_primary_button_create(...)` |
| `src/app/screen_home.c` | Builds the HOME screen |
| `src/app/screen_setup.c` | Builds SETUP; the steppers edit the selected exercise |
| `src/app/screen_session.c` | Builds SESSION; shows what the session logic says |
| `src/app/screen_summary.c` | Builds SUMMARY |
| `src/app/screen_about.c` | Builds ABOUT |
| `src/app/exercises.c/.h` | The array of exercise structs (data only, no LVGL) |
| `src/app/breath_session.c/.h` | The state machine, phases, timer and animation (section 5) |

**Rule of thumb:** screen files only *build and show*; `breath_session.c` *decides*.
They talk through a few functions (or, later, LVGL subjects); see milestone M6
in the learning guide.
