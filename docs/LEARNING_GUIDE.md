# Learning guide: build the Breathing Coach yourself

This guide doesn't give you the code. For each milestone it tells you **what to
build**, **what to read**, **which functions to look up**, and **how you know it
works**. The design is in [DESIGN.md](DESIGN.md).

## How to work

1. Read the milestone and the pages listed. Don't read more than you need.
2. Build the piece yourself: screens in the LVGL Pro Editor, logic in C.
3. Run it (`cmake --build build && ./bin/main`, or F5 in VS Code).
4. Check the "Done when" list.
5. Commit: `git add -A && git commit -m "M3: session screen layout"`.

## Where to read

| What | Where |
|---|---|
| **XML, the Editor, components, subjects** (LVGL Pro) | https://lvgl.io/docs/pro, with step-by-step tutorials at https://lvgl.io/docs/pro/learn-by-examples |
| **The C library** (widgets, styles, animations, timers) | The official LVGL docs website. The same pages are also on your disk in `lvgl/docs/src/`; this guide gives those paths so you can open them in VS Code. |
| **Small working examples** | `lvgl/examples/` (many now come with a `.c` **and** an `.xml` version: compare them!) |
| **Function details** | Search the header files: in VS Code, Ctrl+P → type the function name, or Ctrl+Shift+F in `lvgl/include/` |

> ⚠️ **Version note.** Your LVGL is a very recent development version. Some
> online tutorials use older names. If a function from a tutorial doesn't
> exist, search `lvgl/include/lvgl/api_map/` for the old name, which often
> shows the new one. Example: `lv_subject_init_int()` became
> `lv_subject_create()`.

---

## M0: Set up the LVGL Pro Editor (½ day)

**Build:** Start the Editor (`~/Downloads/LVGL_Pro_Editor-2.1.2-linux.AppImage`)
and create a new project **inside this repository, in a folder named `ui/`**.
Do the Hello World tutorial in it.

**Read (Pro docs):** Introduction · Learn by Examples → Hello World ·
Editor → user interface, hotkeys.

**Done when:** The Editor shows a preview of a screen from `ui/`. Then ask for
help connecting the exported C code to the app (it only has to be done once).

---

## M1: HOME screen (1–2 days)

**Build in the Editor:**
- In `globals.xml`: the colors from DESIGN.md §4 as **constants**, and the fonts as **font** entries.
- **Styles** for: screen background, card, primary button.
- A **component** `exercise_card` with properties: name, purpose, timing, accent color.
- The `home` **screen**: title, subtitle, three `exercise_card`s in a flex column.

**Read (Pro docs):** Syntax overview · Screens · Components · View · API
(component properties) · Constants · Styles · Fonts.
**Read (C docs):** `common-widget-features/layouts/` (flex) ·
`common-widget-features/styles/style-properties.mdx`.

**Look at:** `lvgl/examples/styles/*.xml`, then the matching `.c` file.

**Done when:** HOME matches the sketch in DESIGN.md §2.1 in the Editor preview
**and** in the simulator.

---

## M2: Navigation and the other static screens (1–2 days)

**Build in the Editor:** the `setup`, `about` and `summary` screens (static
for now). Tapping a card opens SETUP; Back returns; ⓘ opens ABOUT.

**Read (Pro docs):** Events (screen load events) · Screens.
**Read (C docs):** `common-widget-features/screens.mdx` · `common-widget-features/events.mdx`.
**Functions to know:** `lv_screen_load_anim()` and the `LV_SCREEN_LOAD_ANIM_*` values.

**Done when:** You can move between all screens with slide animations, and
nothing crashes when you go back and forth 10 times.

---

## M3: SESSION screen layout (1 day)

**Build in the Editor:** the session screen from DESIGN.md §2.3: header row,
the circle, phase word, countdown, hint, progress bar, Pause and Stop. Give
the elements you'll change from C a **name** (e.g. `breath_circle`, `phase_label`).

**Read (C docs):** `widgets/base_widget.mdx` · `widgets/bar.mdx` ·
`common-widget-features/styles/style-properties.mdx` (look for *radius*, *shadow*,
*bg_opa*).
**Tip:** a circle is just a plain object with `radius` set to `LV_RADIUS_CIRCLE`.

**Done when:** The screen looks like the sketch (with fixed text: "Breathe in", "2").

---

## M4: The breathing animation, in C (2–3 days) ⭐ the heart of the app

**Build in C:** Make the circle grow from 120 to 240 px over the inhale time, then
shrink back over the exhale time, smoothly, forever (rounds come later).

**Read (C docs):** `main-modules/animation.mdx`: sections *Creating an
Animation*, *Animation Path*, *Animating in Both Directions*, *Deleting Animations*.
**Look at:** `lvgl/examples/anim/lv_example_anim_1.c` … `_4.c`.
**Functions to look up:** `lv_anim_init` · `lv_anim_set_var` · `lv_anim_set_values` ·
`lv_anim_set_duration` · `lv_anim_set_exec_cb` · `lv_anim_set_path_cb` +
`lv_anim_path_ease_in_out` · `lv_anim_set_completed_cb` · `lv_anim_start` ·
`lv_anim_delete` · `lv_obj_find_by_name` (to get the circle created by the Editor).

**C topics from the PDF guide:** callbacks (1.9), `void *` (1.10).

**Think about:** Should the animation change width/height (the layout moves) or
`transform_scale` (only the drawing scales)? Try both and compare.

**Done when:** The circle breathes smoothly with 2 s in / 4 s out.

---

## M5: Phases, countdown and rounds, in C (2–3 days)

**Build in C:**
- An `enum` for the phases and one for the session state (DESIGN.md §5).
- A `struct` holding the current session (exercise, round, phase, seconds left, state).
- A 1-second timer that counts down and moves to the next phase.
- At each phase change: new phase word, hint, circle color and animation.
- After the last round → SUMMARY screen.

**Read (C docs):** `main-modules/timer.mdx`.
**Functions to look up:** `lv_timer_create` · `lv_timer_pause` · `lv_timer_resume` ·
`lv_timer_reset` · `lv_timer_delete` · `lv_timer_get_user_data` ·
`lv_label_set_text` · `lv_bar_set_value`.
**C topics:** enums (1.7), structs (1.5), `static` (1.11), and the `switch` statement.

**Done when:** A full pursed-lip session (10 rounds) runs and ends on SUMMARY,
with correct numbers all the way.

---

## M6: Connect logic and UI with subjects (2 days)

Instead of finding labels and setting their text, let the UI **watch values**.
Your C logic only changes the value, and every bound label or bar updates by
itself. This is how LVGL Pro apps are meant to be structured.

**Build:** subjects for phase text, seconds left, current round and progress.
Bind them in the XML; change them from C.

**Read (Pro docs):** Subjects (data binding) · `globals.xml`.
**Read (C docs):** `main-modules/data_binding/` (overview, subjects, observers).
**Look at:** `lvgl/examples/others/observer/` and the `*_bind_value` examples
(e.g. `widgets/bar/lv_example_bar_bind_value.c`).
**Functions to look up:** `lv_subject_create` · `lv_subject_set_int` ·
`lv_subject_get_int` · `lv_subject_snprintf` · `lv_label_bind_text` · `lv_bar_bind_value`.

**Done when:** Your session code no longer touches any label or bar directly.

---

## M7: SETUP values, Pause/Resume, Stop (2 days)

**Build:**
- The −/+ steppers change the selected exercise's timings (with limits from DESIGN.md).
- An array of 3 exercise structs; tapping a card selects one.
- Pause/Resume toggles the text and stops/continues both the timer and the animation.
- Stop returns to SETUP and cleans up (delete the timer and the animation!).

**Read (C docs):** `common-widget-features/flags.mdx` · `common-widget-features/parts_and_states.mdx` ·
`widgets/spinbox.mdx` (optional).
**C topics:** arrays of structs, pointers to a struct element (`&exercises[i]`), bit flags (1.8).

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
