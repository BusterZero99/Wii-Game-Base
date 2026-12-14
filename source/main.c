#include <grrlib.h>
#include <stdlib.h>
#include <stdio.h>

#include "input.h"
#include "video.h"

int main(void) {
    if (setup_video() != 0) {
        return 1;
    }

    setup_input();

    while (1) {
        update_input();

        if (home_pressed()) {
            break;
        }

        GRRLIB_FillScreen(RGBA(182, 0, 17, 255));
        GRRLIB_PrintfSystemFont(50, 50, "Test Text", 32, RGBA(255, 255, 255, 255));
        GRRLIB_PrintfSystemFont(50, 90, "Press HOME to exit", 20, RGBA(255, 255, 255, 255));
        GRRLIB_Render();
    }

    shutdown_video();
    return 0;
}