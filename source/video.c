#include <grrlib.h>

#include "video.h"

int setup_video(void) {
    return GRRLIB_Init();
}

void shutdown_video(void) {
    GRRLIB_Exit();
}