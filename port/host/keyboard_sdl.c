#include "keyboard_sdl.h"

static const struct {
    SDL_Keycode key;
    unsigned int button;
} bindings[] = {
    {SDLK_X,         1u << 0},  /* A */
    {SDLK_Z,         1u << 1},  /* B */
    {SDLK_RSHIFT,    1u << 2},  /* Select */
    {SDLK_BACKSPACE, 1u << 2},
    {SDLK_RETURN,    1u << 3},  /* Start */
    {SDLK_RIGHT,     1u << 4},
    {SDLK_LEFT,      1u << 5},
    {SDLK_UP,        1u << 6},
    {SDLK_DOWN,      1u << 7},
    {SDLK_W,         1u << 8},  /* R */
    {SDLK_Q,         1u << 9},  /* L */
    {SDLK_S,         1u << 10}, /* X */
    {SDLK_A,         1u << 11}, /* Y */
};

unsigned int keyboard_button(SDL_Keycode key)
{
    for (unsigned int i = 0; i < sizeof bindings / sizeof bindings[0]; ++i)
        if (bindings[i].key == key)
            return bindings[i].button;
    return 0;
}

static unsigned int held_buttons(unsigned int held)
{
    unsigned int buttons = 0;
    for (unsigned int i = 0; i < sizeof bindings / sizeof bindings[0]; ++i)
        if (held & (1u << i))
            buttons |= bindings[i].button;
    return buttons;
}

void keyboard_handle_event(KeyboardInput *input, const SDL_KeyboardEvent *event)
{
    bool released = event->type == SDL_EVENT_KEY_UP;
    if (!released && event->repeat)
        return;
    for (unsigned int i = 0; i < sizeof bindings / sizeof bindings[0]; ++i) {
        if (bindings[i].key != event->key)
            continue;
        unsigned int binding = 1u << i;
        if (released) {
            input->held &= ~binding;
        } else {
            unsigned int button = bindings[i].button;
            unsigned int buttons = held_buttons(input->held);
            if (!(buttons & button)) {
                input->pressed_button = button;
                input->pressed_chord = buttons | button;
            }
            input->held |= binding;
        }
        return;
    }
}

unsigned int keyboard_sample(KeyboardInput *input)
{
    unsigned int buttons = held_buttons(input->held);
    /* If the latest press ended between samples, use the chord at that press. */
    if (input->pressed_button && !(buttons & input->pressed_button))
        buttons = input->pressed_chord;
    input->pressed_button = 0;
    return buttons;
}
