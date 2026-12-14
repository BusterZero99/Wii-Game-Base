#ifndef DEBUG_H
#define DEBUG_H

#include <stdbool.h>
#include <grrlib.h>

void debug_init(void);
void debug_toggle(void);
void debug_begin_frame(void);
void debug_end_frame(void);
bool debug_is_visible(void);
void debug_draw(GRRLIB_ttfFont *font);

#endif
