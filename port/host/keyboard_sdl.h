#ifndef PORT_KEYBOARD_SDL_H
#define PORT_KEYBOARD_SDL_H

#include <SDL3/SDL_events.h>

typedef struct {
    unsigned int held;
    unsigned int pressed_button;
    unsigned int pressed_chord;
} KeyboardInput;

void keyboard_handle_event(KeyboardInput *input, const SDL_KeyboardEvent *event);
unsigned int keyboard_sample(KeyboardInput *input);
/* The DS button bit KEY is bound to (the same table as the samples), 0 if none. */
unsigned int keyboard_button(SDL_Keycode key);

#endif
