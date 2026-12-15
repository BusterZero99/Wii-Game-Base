#include <grrlib.h>

#include "config.h"
#include "debug.h"
#include "input.h"
#include "scene_manager.h"
#include "scenes/title_scene/title_scene.h"
#include "video.h"

int main(void) {
    if (setup_video() != 0) {
        return 1;
    }

    setup_input();
    debug_init();

    if (!scene_manager_set(&title_scene)) {
        shutdown_video();
        return 1;
    }

    GRRLIB_ttfFont *font = GRRLIB_LoadTTF(WiiSans_ttf, WiiSans_ttf_size);
    if (font == NULL) {
        scene_manager_shutdown();
        shutdown_video();
        return 1;
    }

    while (1) {
        debug_begin_frame();
        update_input();

        if (button_down(0, INPUT_MINUS)) {
            debug_toggle();
        }

        if (button_down(0, INPUT_HOME)) {
            break;
        }

        scene_manager_update();
        scene_manager_draw(font);
        debug_draw(font);
        GRRLIB_Render();
        debug_end_frame();
    }

    scene_manager_shutdown();
    GRRLIB_FreeTTF(font);
    shutdown_video();
    return 0;
}
