#include <wiiuse/wpad.h>

#include "input.h"

void setup_input(void) {
    WPAD_Init();
}

void update_input(void) {
    WPAD_ScanPads();
}

bool home_pressed(void) {
    u32 buttons_down = WPAD_ButtonsDown(WPAD_CHAN_0);
    return (buttons_down & WPAD_BUTTON_HOME) != 0;
}
