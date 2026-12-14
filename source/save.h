#ifndef SAVE_H
#define SAVE_H

#include <stdbool.h>
#include <stdint.h>

#define SAVE_VERSION 1

typedef struct {
    uint32_t magic;
    uint32_t version;
    int32_t score;
    int32_t level;
} SaveData;

bool save_init(void);
void save_defaults(SaveData *data);
bool save_load(SaveData *data);
bool save_write(const SaveData *data);

#endif
