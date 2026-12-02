#ifndef PORT_GAMEPAD_SDL_H
#define PORT_GAMEPAD_SDL_H

#include <SDL3/SDL_events.h>

typedef struct {
    SDL_Gamepad *device;
    unsigned int stick_buttons;
    unsigned int held_buttons;
    unsigned int pressed_button;
    unsigned int pressed_chord;
    unsigned int blocked_buttons;
    unsigned int blocked_stick;
    bool suspended;
} GamepadInput;

void gamepad_refresh(GamepadInput *input);
void gamepad_handle_button(GamepadInput *input, const SDL_GamepadButtonEvent *event);
void gamepad_suspend(GamepadInput *input);
unsigned int gamepad_buttons(GamepadInput *input, bool active);
/* The DS button bit BUTTON is bound to (the same table), 0 if none. */
unsigned int gamepad_button_bit(SDL_GamepadButton button);
void gamepad_close(GamepadInput *input);

#endif
