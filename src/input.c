#include <ogc/pad.h>
#include <wiiuse/wpad.h>

#include "input.h"

static u32 wpad_down[INPUT_MAX_CONTROLLERS];
static u32 wpad_held[INPUT_MAX_CONTROLLERS];
static u32 wpad_up[INPUT_MAX_CONTROLLERS];
static u32 gc_down[INPUT_MAX_CONTROLLERS];
static u32 gc_held[INPUT_MAX_CONTROLLERS];
static u32 gc_up[INPUT_MAX_CONTROLLERS];
static u32 gc_status;
static bool wpad_connected[INPUT_MAX_CONTROLLERS];

static u32 wpad_button_mask(InputButton button) {
    switch (button) {
        case INPUT_A: return WPAD_BUTTON_A | WPAD_CLASSIC_BUTTON_A;
        case INPUT_B: return WPAD_BUTTON_B | WPAD_CLASSIC_BUTTON_B;
        case INPUT_X: return WPAD_CLASSIC_BUTTON_X;
        case INPUT_Y: return WPAD_CLASSIC_BUTTON_Y;
        case INPUT_START:
        case INPUT_PLUS:
            return WPAD_BUTTON_PLUS | WPAD_CLASSIC_BUTTON_PLUS;
        case INPUT_MINUS:
            return WPAD_BUTTON_MINUS | WPAD_CLASSIC_BUTTON_MINUS;
        case INPUT_HOME:
            return WPAD_BUTTON_HOME | WPAD_CLASSIC_BUTTON_HOME;
        case INPUT_1: return WPAD_BUTTON_1;
        case INPUT_2: return WPAD_BUTTON_2;
        case INPUT_L: return WPAD_CLASSIC_BUTTON_FULL_L;
        case INPUT_R: return WPAD_CLASSIC_BUTTON_FULL_R;
        case INPUT_Z: return 0;
        case INPUT_ZL: return WPAD_CLASSIC_BUTTON_ZL;
        case INPUT_ZR: return WPAD_CLASSIC_BUTTON_ZR;
        case INPUT_UP: return WPAD_BUTTON_UP | WPAD_CLASSIC_BUTTON_UP;
        case INPUT_DOWN: return WPAD_BUTTON_DOWN | WPAD_CLASSIC_BUTTON_DOWN;
        case INPUT_LEFT: return WPAD_BUTTON_LEFT | WPAD_CLASSIC_BUTTON_LEFT;
        case INPUT_RIGHT: return WPAD_BUTTON_RIGHT | WPAD_CLASSIC_BUTTON_RIGHT;
    }

    return 0;
}

static u32 gc_button_mask(InputButton button) {
    switch (button) {
        case INPUT_A: return PAD_BUTTON_A;
        case INPUT_B: return PAD_BUTTON_B;
        case INPUT_X: return PAD_BUTTON_X;
        case INPUT_Y: return PAD_BUTTON_Y;
        case INPUT_START:
        case INPUT_PLUS:
            return PAD_BUTTON_START;
        case INPUT_L: return PAD_TRIGGER_L;
        case INPUT_R: return PAD_TRIGGER_R;
        case INPUT_Z: return PAD_TRIGGER_Z;
        case INPUT_UP: return PAD_BUTTON_UP;
        case INPUT_DOWN: return PAD_BUTTON_DOWN;
        case INPUT_LEFT: return PAD_BUTTON_LEFT;
        case INPUT_RIGHT: return PAD_BUTTON_RIGHT;
        default: return 0;
    }
}

void setup_input(void) {
    WPAD_Init();
    PAD_Init();

    for (uint32_t i = 0; i < INPUT_MAX_CONTROLLERS; i++) {
        wpad_down[i] = 0;
        wpad_held[i] = 0;
        wpad_up[i] = 0;
        gc_down[i] = 0;
        gc_held[i] = 0;
        gc_up[i] = 0;
        wpad_connected[i] = false;
    }
}

void update_input(void) {
    WPAD_ScanPads();
    gc_status = PAD_ScanPads();

    for (uint32_t i = 0; i < INPUT_MAX_CONTROLLERS; i++) {
        wpad_down[i] = WPAD_ButtonsDown(i);
        wpad_held[i] = WPAD_ButtonsHeld(i);
        wpad_up[i] = WPAD_ButtonsUp(i);

        u32 expansion = 0;
        wpad_connected[i] = WPAD_Probe(i, &expansion) == 0;

        gc_down[i] = PAD_ButtonsDown(i);
        gc_held[i] = PAD_ButtonsHeld(i);
        gc_up[i] = PAD_ButtonsUp(i);
    }
}

bool input_connected(uint32_t channel) {
    if (channel >= INPUT_MAX_CONTROLLERS) {
        return false;
    }

    return wpad_connected[channel] || ((gc_status & (1u << channel)) != 0);
}

bool button_down(uint32_t channel, InputButton button) {
    if (channel >= INPUT_MAX_CONTROLLERS) {
        return false;
    }

    return ((wpad_down[channel] & wpad_button_mask(button)) != 0) ||
           ((gc_down[channel] & gc_button_mask(button)) != 0);
}

bool button_held(uint32_t channel, InputButton button) {
    if (channel >= INPUT_MAX_CONTROLLERS) {
        return false;
    }

    return ((wpad_held[channel] & wpad_button_mask(button)) != 0) ||
           ((gc_held[channel] & gc_button_mask(button)) != 0);
}

bool button_up(uint32_t channel, InputButton button) {
    if (channel >= INPUT_MAX_CONTROLLERS) {
        return false;
    }

    return ((wpad_up[channel] & wpad_button_mask(button)) != 0) ||
           ((gc_up[channel] & gc_button_mask(button)) != 0);
}
