#include "gamepad_sdl.h"

enum {
    DPAD_RIGHT = 1u << 4,
    DPAD_LEFT = 1u << 5,
    DPAD_UP = 1u << 6,
    DPAD_DOWN = 1u << 7,
    DPAD_HORIZONTAL = DPAD_RIGHT | DPAD_LEFT,
    DPAD_VERTICAL = DPAD_UP | DPAD_DOWN,
    STICK_PRESS = 32768 * 55 / 100,
    STICK_RELEASE = 32768 * 40 / 100,
};

static const SDL_GamepadButton bindings[] = {
    SDL_GAMEPAD_BUTTON_EAST, SDL_GAMEPAD_BUTTON_SOUTH,
    SDL_GAMEPAD_BUTTON_BACK, SDL_GAMEPAD_BUTTON_START,
    SDL_GAMEPAD_BUTTON_DPAD_RIGHT, SDL_GAMEPAD_BUTTON_DPAD_LEFT,
    SDL_GAMEPAD_BUTTON_DPAD_UP, SDL_GAMEPAD_BUTTON_DPAD_DOWN,
    SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, SDL_GAMEPAD_BUTTON_LEFT_SHOULDER,
    SDL_GAMEPAD_BUTTON_NORTH, SDL_GAMEPAD_BUTTON_WEST,
};

unsigned int gamepad_button_bit(SDL_GamepadButton button)
{
    for (unsigned int i = 0; i < sizeof bindings / sizeof bindings[0]; i++)
        if (bindings[i] == button)
            return 1u << i;
    return 0;
}

void gamepad_close(GamepadInput *input)
{
    if (input->device)
        SDL_CloseGamepad(input->device);
    *input = (GamepadInput){0};
}

void gamepad_refresh(GamepadInput *input)
{
    if (input->device && SDL_GamepadConnected(input->device))
        return;
    bool suspended = input->suspended;
    gamepad_close(input);
    input->suspended = suspended;
    int count = 0;
    SDL_JoystickID *ids = SDL_GetGamepads(&count);
    for (int i = 0; ids && i < count && !input->device; i++)
        input->device = SDL_OpenGamepad(ids[i]);
    SDL_free(ids);
}

static unsigned int stick_axis(int value, unsigned int held, unsigned int negative, unsigned int positive)
{
    /* A lower release threshold prevents chatter near the press threshold. */
    if (value <= -((held & negative) ? STICK_RELEASE : STICK_PRESS))
        return negative;
    if (value >= ((held & positive) ? STICK_RELEASE : STICK_PRESS))
        return positive;
    return 0;
}

static unsigned int read_buttons(SDL_Gamepad *device)
{
    unsigned int keys = 0;
    for (unsigned int i = 0; i < sizeof bindings / sizeof bindings[0]; i++)
        if (SDL_GetGamepadButton(device, bindings[i]))
            keys |= 1u << i;
    return keys;
}

void gamepad_handle_button(GamepadInput *input, const SDL_GamepadButtonEvent *event)
{
    if (!input->device || event->which != SDL_GetGamepadID(input->device))
        return;
    for (unsigned int i = 0; i < sizeof bindings / sizeof bindings[0]; i++) {
        if (event->button != bindings[i])
            continue;
        unsigned int button = 1u << i;
        if (event->type == SDL_EVENT_GAMEPAD_BUTTON_UP) {
            input->held_buttons &= ~button;
            input->blocked_buttons &= ~button;
        } else {
            if (!input->suspended && !(input->held_buttons & button)) {
                input->pressed_button = button;
                input->pressed_chord = (input->held_buttons | button) & ~input->blocked_buttons;
            }
            input->held_buttons |= button;
        }
        return;
    }
}

void gamepad_suspend(GamepadInput *input)
{
    input->suspended = true;
    input->pressed_button = 0;
}

unsigned int gamepad_buttons(GamepadInput *input, bool active)
{
    if (!active)
        gamepad_suspend(input);
    if (!input->device)
        return 0;

    int x = SDL_GetGamepadAxis(input->device, SDL_GAMEPAD_AXIS_LEFTX);
    int y = SDL_GetGamepadAxis(input->device, SDL_GAMEPAD_AXIS_LEFTY);
    input->stick_buttons = stick_axis(x, input->stick_buttons, DPAD_LEFT, DPAD_RIGHT) |
                           stick_axis(y, input->stick_buttons, DPAD_UP, DPAD_DOWN);
    if (!active)
        return 0;

    unsigned int keys = read_buttons(input->device);
    input->held_buttons = keys;
    unsigned int stick = input->stick_buttons;
    /* Record both sources before D-pad priority can hide a held stick direction. */
    if (input->suspended) {
        input->blocked_buttons = keys;
        input->blocked_stick = stick;
        input->suspended = false;
    }
    input->blocked_buttons &= keys;
    input->blocked_stick &= stick;
    keys &= ~input->blocked_buttons;
    stick &= ~input->blocked_stick;

    /* Preserve a tap that ended before the sample, as for keyboard input. */
    if (input->pressed_button && !(keys & input->pressed_button))
        keys = input->pressed_chord;
    input->pressed_button = 0;

    if (keys & DPAD_HORIZONTAL)
        stick &= ~DPAD_HORIZONTAL;
    if (keys & DPAD_VERTICAL)
        stick &= ~DPAD_VERTICAL;
    return keys | stick;
}
