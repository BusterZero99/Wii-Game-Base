#ifndef CONFIG_H
#define CONFIG_H

#include <grrlib.h>

extern const u8 WiiSans_ttf[];
extern const u32 WiiSans_ttf_size;

#define TITLE_TEXT_SIZE       32
#define BODY_TEXT_SIZE        20
#define TEXT_MARGIN_X         50
#define TITLE_TEXT_Y          50
#define BODY_FIRST_TEXT_Y     90

#define BACKGROUND_COLOUR      RGBA(182, 0, 17, 255)
#define TEXT_COLOUR            RGBA(255, 255, 255, 255)

#define TEST_TITLE_TEXT       "Test Text"
#define HOME_EXIT_TEXT        "Press HOME to exit"

#endif
