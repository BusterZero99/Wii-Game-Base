#include <stddef.h>

#include "scene_manager.h"

static const Scene *current_scene;

bool scene_manager_set(const Scene *scene) {
    if (scene == NULL) {
        return false;
    }

    if (scene == current_scene) {
        return true;
    }

    if (current_scene != NULL && current_scene->exit != NULL) {
        current_scene->exit();
    }

    current_scene = scene;
    if (current_scene->enter != NULL) {
        current_scene->enter();
    }

    return true;
}

void scene_manager_update(void) {
    if (current_scene != NULL && current_scene->update != NULL) {
        current_scene->update();
    }
}

void scene_manager_draw(GRRLIB_ttfFont *font) {
    if (current_scene != NULL && current_scene->draw != NULL) {
        current_scene->draw(font);
    }
}

void scene_manager_shutdown(void) {
    if (current_scene != NULL && current_scene->exit != NULL) {
        current_scene->exit();
    }

    current_scene = NULL;
}