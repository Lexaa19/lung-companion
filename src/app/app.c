/**
 * @file app.c
 * Lung Companion: breathing coach.
 *
 * This is your starting point. Right now it only shows one label so you can
 * check that the project builds and runs. Replace it step by step, following
 * docs/DESIGN.md (what to build) and docs/LEARNING_GUIDE.md (what to look up).
 */

#include "lvgl/lvgl.h"
#include "app.h"

void app_init(void)
{
    lv_obj_t * label = lv_label_create(lv_screen_active());
    lv_label_set_text(label, "Lung Companion\nReady to build!");
    lv_obj_center(label);

    /* Milestone 1 starts here: see docs/LEARNING_GUIDE.md */
}
