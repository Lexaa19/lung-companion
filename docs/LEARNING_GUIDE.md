# Learning guide: build the Breathing Coach yourself (pure C + LVGL)

This guide doesn't give you the code. For each milestone it tells you **what to
build**, **what to read**, **which functions to look up**, and **how you know it
works**. The design is in [DESIGN.md](DESIGN.md), including the suggested file
layout (section 5, "Code organization").

## How to work

1. Read the milestone and the pages listed. Don't read more than you need.
2. Write the code yourself: type it, don't copy-paste.
3. Run it: `cmake --build build && ./bin/main`, or F5 in VS Code.
4. Check the "Done when" list.
5. Commit: `git add -A && git commit -m "M3: session screen layout"`.

## Where to read

| What | Where |
|---|---|
| **LVGL docs** (widgets, styles, animations, timers…) | The official LVGL documentation website. The same pages are on your disk in `lvgl/docs/src/`, and this guide gives those paths so you can open them in VS Code. |
| **Small working examples** | `lvgl/examples/`: read the `.c` files (ignore the `.xml` ones, they are for LVGL Pro). Try one by calling it from `app_init()`, e.g. `lv_example_anim_1();` |
| **Function details** | The header files: in VS Code, Ctrl+click a function name, or Ctrl+Shift+F in `lvgl/include/lvgl/` |
| **C concepts** | Your PDF: *LVGL Learning Guide*, Part 1 |

> ⚠️ **Version note.** Your LVGL is a very recent development version. Some
> online tutorials use older names. If a function from a tutorial doesn't
> exist, search `lvgl/include/lvgl/api_map/` for the old name, which often
> shows the new one. Example: `lv_subject_init_int()` became `lv_subject_create()`.

---

## M0: Warm-up (½ day)

**Build:** Replace the label in `app_init()` with `lv_example_button_basic();` (or any
example), run it, then read its source and change something (text, size, color).
Then put back your own label.

**Read:** `getting_started/` · `common-widget-features/basics.mdx` · `common-widget-features/tree.mdx`.

**Done when:** You can explain what `lv_screen_active()`, the parent argument
and `lv_obj_align()` do.

---

## M1: Theme and HOME screen (2 days)

**Build:**
- `ui_theme.c`: the colors from DESIGN.md §4, and `static lv_style_t` styles for
  screen background, card, primary button, title text, muted text.
- `ui_widgets.c`: a function `ui_exercise_card_create(parent, …)` that builds one
  card and **returns** it (`lv_obj_t *`).
- `screen_home.c`: a function that creates the HOME screen: title, subtitle,
  three cards in a flex column.

**Read:** `common-widget-features/styles/overview.mdx` ·
`common-widget-features/styles/style-properties.mdx` · `common-widget-features/layouts/` (flex) ·
`widgets/label.mdx` · `main-modules/fonts/` · `main-modules/color.mdx`.
**Look at:** `lvgl/examples/styles/` (e.g. `lv_example_style_background.c`, `lv_example_style_text.c`, `lv_example_style_shadow.c`) and `lvgl/examples/layouts/flex/lv_example_flex_align.c`.
**Functions to look up:** `lv_style_init` · `lv_style_set_bg_color` · `lv_style_set_radius` ·
`lv_style_set_pad_all` · `lv_style_set_text_font` · `lv_obj_add_style` · `lv_color_hex` ·
`lv_obj_set_flex_flow` · `lv_obj_set_style_pad_row` · `lv_font_montserrat_28`.

**C topics:** headers (1.1), `static` (1.11), functions that return pointers (1.2–1.3).

**Done when:** HOME matches the sketch in DESIGN.md §2.1, and all colors come
from `ui_theme.c` (no `lv_color_hex()` scattered in screen files).

---

## M2: Navigation and the static screens (1–2 days)

**Build:** SETUP, ABOUT and SUMMARY screens (static text for now). Tapping a card
opens SETUP, Back returns to HOME, ⓘ opens ABOUT, with slide animations.

**Read:** `common-widget-features/screens.mdx` · `common-widget-features/events.mdx` ·
`widgets/button.mdx`.
**Look at:** `lvgl/examples/widgets/button/lv_example_button_event.c` · `lvgl/examples/event/lv_example_event_click.c`.
**Functions to look up:** `lv_obj_create(NULL)` (a new screen) · `lv_screen_load_anim` and
`LV_SCREEN_LOAD_ANIM_MOVE_LEFT` · `lv_obj_add_event_cb` · `LV_EVENT_CLICKED` ·
`lv_event_get_user_data`.

**Think about:** Should a screen be created once and kept, or created each time and
deleted when you leave? (Look at the `auto_del` parameter of `lv_screen_load_anim`.)

**Done when:** You can move between all screens, and going back and forth 10 times
doesn't crash or slow down.

---

## M3: SESSION screen layout (1 day)

**Build:** the session screen from DESIGN.md §2.3: header row, circle, phase
word, countdown, hint, progress bar, Pause and Stop. Keep pointers to the
objects you'll change later (circle, labels, bar) in `static` variables or a struct.

**Read:** `widgets/base_widget.mdx` · `widgets/bar.mdx` ·
`common-widget-features/styles/style-properties.mdx` (look for *radius*, *shadow*, *bg_opa*).
**Tip:** a circle is a plain `lv_obj_create()` object with radius `LV_RADIUS_CIRCLE`.

**Done when:** The screen looks like the sketch, with fixed text ("Breathe in", "2").

---

## M4: The breathing animation (2–3 days) ⭐ the heart of the app

**Build:** Make the circle grow from 120 to 240 px over the inhale time, then
shrink back over the exhale time, smoothly, forever (rounds come later).

**Read:** `main-modules/animation.mdx`: sections *Creating an Animation*,
*Animation Path*, *Animating in Both Directions*, *Deleting Animations*.
**Look at:** `lvgl/examples/anim/lv_example_anim_1.c` … `_4.c`.
**Functions to look up:** `lv_anim_init` · `lv_anim_set_var` · `lv_anim_set_values` ·
`lv_anim_set_duration` · `lv_anim_set_exec_cb` · `lv_anim_set_path_cb` +
`lv_anim_path_ease_in_out` · `lv_anim_set_completed_cb` · `lv_anim_start` · `lv_anim_delete`.

**C topics:** function pointers and callbacks (1.9), `void *` (1.10).

**Think about:** Animate width/height (the layout moves) or `transform_scale`
(only the drawing scales)? Try both and compare.

**Done when:** The circle breathes smoothly with 2 s in / 4 s out.

---

## M5: Phases, countdown and rounds (2–3 days)

**Build** in `breath_session.c`:
- An `enum` for the phases and one for the session state (DESIGN.md §5).
- A `struct` holding the current session (exercise, round, phase, seconds left, state).
- A 1-second timer that counts down and moves to the next phase.
- At each phase change: new phase word, hint, circle color and animation.
- After the last round → SUMMARY screen.

**Read:** `main-modules/timer.mdx`.
**Functions to look up:** `lv_timer_create` · `lv_timer_pause` · `lv_timer_resume` ·
`lv_timer_reset` · `lv_timer_delete` · `lv_timer_get_user_data` ·
`lv_label_set_text_fmt` · `lv_bar_set_value`.
**C topics:** enums (1.7), structs (1.5), `static` (1.11), the `switch` statement.

**Done when:** A full pursed-lip session (10 rounds) runs and ends on SUMMARY,
with correct numbers all the way.

---

## M6: Separate logic from screens with subjects (2 days)

Instead of `breath_session.c` changing labels directly, let it change **values**
(subjects), and let the screen **bind** its labels and bar to them. Then the
logic doesn't need to know anything about the screen.

**Read:** `main-modules/data_binding/` (overview, subjects, observers).
**Look at:** `lvgl/examples/others/observer/` and the `*_bind_value.c` examples
(e.g. `lvgl/examples/widgets/bar/lv_example_bar_bind_value.c`).
**Functions to look up:** `lv_subject_create` · `lv_subject_set_int` · `lv_subject_get_int` ·
`lv_subject_snprintf` · `lv_label_bind_text` · `lv_bar_bind_value`.

**Done when:** `breath_session.c` doesn't `#include` any screen file, and no
longer touches a label or bar directly.

---

## M7: SETUP values, Pause/Resume, Stop (2 days)

**Build:**
- `exercises.c`: an array of 3 exercise structs (DESIGN.md §3); tapping a card selects one.
- `ui_stepper_create()`: a reusable "− value +" row; the steppers edit the selected exercise, within the limits in DESIGN.md.
- Pause/Resume toggles its text and stops/continues both the timer and the animation.
- Stop returns to SETUP and cleans up (delete the timer and the animation!).

**Read:** `common-widget-features/flags.mdx` · `common-widget-features/parts_and_states.mdx`.
**C topics:** arrays of structs, pointers to an array element (`&exercises[i]`), bit flags (1.8).

**Done when:** Start → Pause → Resume → Stop → Start again works 10 times in a
row without glitches or crashes.

---

## M8: Polish (1–2 days)

- Smooth circle color changes: `common-widget-features/styles/transitions.mdx`
  (`lv_style_transition_dsc_init`).
- A soft glow: the *shadow* style properties.
- Dim the circle while paused: `opa` / `bg_opa`.
- Check every screen against DESIGN.md §4 (sizes, colors, spacing).

---

## M9 (bonus): Weekly stats

Count finished sessions per day for the last 7 days and show them on HOME as a
small bar chart. **Read:** `widgets/chart.mdx`.

---

## When you're stuck

1. Read the **first** compiler error; the others are often caused by it.
2. Check §4.4 "Common problems" in the PDF guide.
3. Find a similar example in `lvgl/examples/` and compare it with your code.
4. Use the debugger (F5) and a breakpoint inside your callback.
5. Ask, and paste the error and the code around it.
