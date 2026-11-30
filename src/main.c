/**
 * @file main.c
 * Starts LVGL, opens the simulator window and runs the app.
 * You normally don't need to change this file: your app starts in app/app.c.
 */

#ifndef _DEFAULT_SOURCE
  #define _DEFAULT_SOURCE /* needed for usleep() */
#endif

#include <unistd.h>
#include "lvgl/lvgl.h"
#include "hal/hal.h"
#include "app/app.h"

int main(void)
{
    /* 1. Start LVGL */
    lv_init();

    /* 2. Create the simulator window (320 x 480, portrait) plus mouse and keyboard */
    sdl_hal_init(320, 480);

    /* 3. Build the user interface: this is where YOUR code begins */
    app_init();

    /* 4. Main loop: LVGL does all its work inside lv_timer_handler() */
    while(1) {
        uint32_t sleep_ms = lv_timer_handler();
        if(sleep_ms == LV_NO_TIMER_READY) {
            sleep_ms = LV_DEF_REFR_PERIOD;
        }
        usleep(sleep_ms * 1000);
    }

    return 0;
}
