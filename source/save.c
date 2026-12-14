#include <fat.h>
#include <stdio.h>
#include <string.h>

#include "config.h"
#include "save.h"

static bool storage_ready;

bool save_init(void) {
    storage_ready = fatInitDefault();

    if (storage_ready) {
        mkdir("sd:/apps", 0777);
        mkdir(SAVE_APP_DIR, 0777);
        storage_ready = true;
    }

    return storage_ready;
}

void save_defaults(SaveData *data) {
    if (data != NULL) {
        memset(data, 0, sizeof(*data));
        data->magic = SAVE_MAGIC;
        data->version = SAVE_VERSION;
        data->level = 1;
    }
}

bool save_load(SaveData *data) {
    if (!storage_ready || data == NULL) {
        return false;
    }

    FILE *file = fopen(SAVE_FILE_PATH, "rb");
    if (file == NULL) {
        save_defaults(data);
        return false;
    }

    SaveData loaded;
    memset(&loaded, 0, sizeof(loaded));

    bool loaded_ok = fread(&loaded, sizeof(loaded), 1, file) == 1;
    fclose(file);

    if (!loaded_ok || loaded.magic != SAVE_MAGIC || loaded.version != SAVE_VERSION) {
        save_defaults(data);
        return false;
    }

    *data = loaded;
    return true;
}

bool save_write(const SaveData *data) {
    if (!storage_ready || data == NULL) {
        return false;
    }

    if (data->magic != SAVE_MAGIC || data->version != SAVE_VERSION) {
        return false;
    }

    FILE *file = fopen(SAVE_FILE_PATH, "wb");
    if (file == NULL) {
        return false;
    }

    bool saved = fwrite(data, sizeof(*data), 1, file) == 1;
    if (fclose(file) != 0) {
        saved = false;
    }

    return saved;
}
