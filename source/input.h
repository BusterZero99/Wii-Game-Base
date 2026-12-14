#ifndef INPUT_H
#define INPUT_H

#include <stdbool.h>
#include <stdint.h>

#define INPUT_MAX_CONTROLLERS 4

typedef enum {
    INPUT_A,
    INPUT_B,
    INPUT_X,
    INPUT_Y,
    INPUT_START,
    INPUT_PLUS,
    INPUT_MINUS,
    INPUT_HOME,
    INPUT_1,
    INPUT_2,
    INPUT_L,
    INPUT_R,
    INPUT_Z,
    INPUT_ZL,
    INPUT_ZR,
    INPUT_UP,
    INPUT_DOWN,
    INPUT_LEFT,
    INPUT_RIGHT
} InputButton;

void setup_input(void);
void update_input(void);

bool input_connected(uint32_t channel);
bool button_down(uint32_t channel, InputButton button);
bool button_held(uint32_t channel, InputButton button);
bool button_up(uint32_t channel, InputButton button);

#endif
