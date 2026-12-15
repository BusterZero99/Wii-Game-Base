#include <grrlib.h>
#include <stdlib.h>
#include <stdio.h>

#include "debug.h"
#include "config.h"
#include "input.h"
#include "video.h"

int main(void) {
    if (setup_video() != 0) {
        return 1;
    }

    setup_input();
    debug_init();

    GRRLIB_ttfFont *font = GRRLIB_LoadTTF(WiiSans_ttf, WiiSans_ttf_size);
    if (font == NULL) {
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

        GRRLIB_FillScreen(BACKGROUND_COLOUR);
        GRRLIB_PrintfTTF(TEXT_MARGIN_X, TITLE_TEXT_Y, font, TEST_TITLE_TEXT, TITLE_TEXT_SIZE, TEXT_COLOUR);
        GRRLIB_PrintfTTF(TEXT_MARGIN_X, BODY_FIRST_TEXT_Y, font, HOME_EXIT_TEXT, BODY_TEXT_SIZE, TEXT_COLOUR);
        debug_draw(font);
        GRRLIB_Render();
        debug_end_frame();
    }

    GRRLIB_FreeTTF(font);
    shutdown_video();
    return 0;
}
