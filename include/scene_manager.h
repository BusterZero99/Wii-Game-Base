#ifndef SCENE_MANAGER_H
#define SCENE_MANAGER_H

#include <stdbool.h>
#include <grrlib.h>

#include "scene.h"

bool scene_manager_set(const Scene *scene);
void scene_manager_update(void);
void scene_manager_draw(GRRLIB_ttfFont *font);
void scene_manager_shutdown(void);

#endif