# Lung Companion

A breathing coach for a small touchscreen device, built with
[LVGL](https://lvgl.io) and the LVGL Pro Editor. It guides people through
breathing exercises used in pulmonary rehabilitation (pursed-lip, belly and box
breathing) with a calm animated circle.

> **Not a medical device.** This app helps people practise breathing
> techniques. It does not diagnose, monitor or treat any condition. Follow the
> advice of your doctor or respiratory therapist.

Status: 🚧 learning project, in progress.

## Run it on your PC

Requirements (Debian/Ubuntu): `sudo apt install build-essential cmake ninja-build libsdl2-dev`

```bash
git clone --recursive <this repository's URL>
cd lung-companion
cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build
./bin/main
```

Or open `lung-companion.code-workspace` in VS Code and press **F5**.

## Project layout

```
src/main.c        starts LVGL and the simulator window (rarely changed)
src/hal/          PC "hardware": SDL window, mouse and keyboard
src/app/          the app's logic (C)
ui/               the screens, designed in the LVGL Pro Editor (XML)
lv_conf.h         LVGL configuration
lvgl/             the LVGL library (git submodule)
docs/DESIGN.md    what the app looks like and how it behaves
docs/LEARNING_GUIDE.md   milestones and what to read for each
```

## Credits

- [LVGL](https://github.com/lvgl/lvgl): MIT license.
- `src/hal/`, `src/mouse_cursor_icon.c` and the VS Code setup come from
  [lv_port_pc_vscode](https://github.com/lvgl/lv_port_pc_vscode): MIT license.
