#ifndef SCENE_H
#define SCENE_H

#include <grrlib.h>

typedef struct {
    void (*enter)(void);
    void (*update)(void);
    void (*draw)(GRRLIB_ttfFont *font);
    void (*exit)(void);
} Scene;

#endif