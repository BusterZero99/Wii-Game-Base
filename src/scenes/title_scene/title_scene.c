#include <stddef.h>

#include "config.h"
#include "title_scene.h"

static void title_scene_draw(GRRLIB_ttfFont *font) {
    GRRLIB_FillScreen(BACKGROUND_COLOUR);
    GRRLIB_PrintfTTF(TEXT_MARGIN_X, TITLE_TEXT_Y, font, TEST_TITLE_TEXT, TITLE_TEXT_SIZE, TEXT_COLOUR);
    GRRLIB_PrintfTTF(TEXT_MARGIN_X, BODY_FIRST_TEXT_Y, font, HOME_EXIT_TEXT, BODY_TEXT_SIZE, TEXT_COLOUR);
}

const Scene title_scene = {
    .enter = NULL,
    .update = NULL,
    .draw = title_scene_draw,
    .exit = NULL,
};