#include <grrlib.h>
#include <stdlib.h>
#include <stdio.h>

#include "input.h"
#include "video.h"

extern const u8 WiiSans_ttf[];
extern const u32 WiiSans_ttf_size;

int main(void) {
    if (setup_video() != 0) {
        return 1;
    }

    setup_input();

    GRRLIB_ttfFont *font = GRRLIB_LoadTTF(WiiSans_ttf, WiiSans_ttf_size);
    if (font == NULL) {
        shutdown_video();
        return 1;
    }

    while (1) {
        update_input();

        if (button_down(0, INPUT_HOME)) {
            break;
        }

        GRRLIB_FillScreen(RGBA(182, 0, 17, 255));
        GRRLIB_PrintfTTF(50, 50, font, "Test Text", 32, RGBA(255, 255, 255, 255));
        GRRLIB_PrintfTTF(50, 90, font, "Press HOME to exit", 20, RGBA(255, 255, 255, 255));
        GRRLIB_Render();
    }

    GRRLIB_FreeTTF(font);
    shutdown_video();
    return 0;
}