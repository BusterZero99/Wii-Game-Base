#include <malloc.h>
#include <stdio.h>
#include <ogc/lwp_watchdog.h>

#include "debug.h"
#include "input.h"

#ifdef DEBUG_BUILD

static bool visible;
static u64 frame_start;
static u64 second_start;
static unsigned int frame_count;
static unsigned int fps;
static float frame_ms;

void debug_init(void) {
    visible = true;
    frame_start = gettime();
    second_start = frame_start;
    frame_count = 0;
    fps = 0;
    frame_ms = 0.0f;
}

void debug_toggle(void) {
    visible = !visible;
}

void debug_begin_frame(void) {
    frame_start = gettime();
}

void debug_end_frame(void) {
    u64 now = gettime();
    u64 elapsed = diff_ticks(frame_start, now);

    frame_ms = (float)ticks_to_microsecs(elapsed) / 1000.0f;
    frame_count++;

    if (ticks_to_secs(diff_ticks(second_start, now)) >= 1) {
        fps = frame_count;
        frame_count = 0;
        second_start = now;
    }
}

bool debug_is_visible(void) {
    return visible;
}

void debug_draw(GRRLIB_ttfFont *font) {
    char text[128];

    if (!visible || font == NULL) {
        return;
    }

    GRRLIB_FillRect(10, 10, 360, 105, RGBA(0, 0, 0, 180));

    snprintf(text, sizeof(text), "DEBUG MENU  FPS: %u  Frame: %.2f ms", fps, frame_ms);
    GRRLIB_PrintfTTF(20, 20, font, text, 16, RGBA(255, 255, 255, 255));

    snprintf(text, sizeof(text), "Free memory: %u bytes", (unsigned int)getFreeSize());
    GRRLIB_PrintfTTF(20, 45, font, text, 16, RGBA(255, 255, 255, 255));

    GRRLIB_PrintfTTF(20, 70, font, "Controllers: channel 0-3", 16, RGBA(255, 255, 255, 255));
    GRRLIB_PrintfTTF(20, 95, font, "Press MINUS to toggle", 16, RGBA(255, 255, 255, 255));
}

#else

void debug_init(void) {}
void debug_toggle(void) {}
void debug_begin_frame(void) {}
void debug_end_frame(void) {}
bool debug_is_visible(void) { return false; }
void debug_draw(GRRLIB_ttfFont *font) { (void)font; }

#endif
