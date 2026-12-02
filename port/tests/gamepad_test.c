#include <SDL3/SDL.h>
#include <assert.h>
#include <stdio.h>

#include "gamepad_sdl.h"

static void move_stick(SDL_Joystick *joystick, Sint16 x, Sint16 y)
{
    assert(SDL_SetJoystickVirtualAxis(joystick, SDL_GAMEPAD_AXIS_LEFTX, x));
    assert(SDL_SetJoystickVirtualAxis(joystick, SDL_GAMEPAD_AXIS_LEFTY, y));
    SDL_UpdateJoysticks();
}

static void set_button(SDL_Joystick *joystick, SDL_GamepadButton button, bool down)
{
    assert(SDL_SetJoystickVirtualButton(joystick, button, down));
    SDL_UpdateJoysticks();
}

static void poll_buttons(GamepadInput *input)
{
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN || event.type == SDL_EVENT_GAMEPAD_BUTTON_UP)
            gamepad_handle_button(input, &event.gbutton);
    }
}

static unsigned int window_buttons(GamepadInput *input, SDL_Window *window)
{
    poll_buttons(input);
    return gamepad_buttons(input, SDL_GetKeyboardFocus() == window);
}

int main(void)
{
    enum { A = 1u << 0, SELECT = 1u << 2, RIGHT = 1u << 4, LEFT = 1u << 5, UP = 1u << 6, DOWN = 1u << 7 };
    assert(SDL_SetHintWithPriority(SDL_HINT_VIDEO_DRIVER, "dummy", SDL_HINT_OVERRIDE));
    assert(SDL_SetHintWithPriority(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1", SDL_HINT_OVERRIDE));
    assert(SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD));
    SDL_Window *window = SDL_CreateWindow("Gamepad input test", 320, 240, 0);
    assert(window);
    SDL_PumpEvents();
    assert(SDL_GetKeyboardFocus() == window);
    SDL_VirtualJoystickDesc desc;
    SDL_INIT_INTERFACE(&desc);
    desc.type = SDL_JOYSTICK_TYPE_GAMEPAD;
    desc.naxes = SDL_GAMEPAD_AXIS_COUNT;
    desc.nbuttons = SDL_GAMEPAD_BUTTON_DPAD_RIGHT + 1;
    SDL_JoystickID id = SDL_AttachVirtualJoystick(&desc);
    assert(id);
    GamepadInput input = {.device = SDL_OpenGamepad(id)};
    assert(input.device);
    SDL_Joystick *joystick = SDL_GetGamepadJoystick(input.device);
    assert(joystick);
    assert(window_buttons(&input, window) == 0);

    set_button(joystick, SDL_GAMEPAD_BUTTON_EAST, true);
    set_button(joystick, SDL_GAMEPAD_BUTTON_EAST, false);
    assert(window_buttons(&input, window) == A);
    assert(window_buttons(&input, window) == 0);

    set_button(joystick, SDL_GAMEPAD_BUTTON_BACK, true);
    set_button(joystick, SDL_GAMEPAD_BUTTON_EAST, true);
    set_button(joystick, SDL_GAMEPAD_BUTTON_EAST, false);
    set_button(joystick, SDL_GAMEPAD_BUTTON_BACK, false);
    assert(window_buttons(&input, window) == (SELECT | A));
    assert(window_buttons(&input, window) == 0);

    set_button(joystick, SDL_GAMEPAD_BUTTON_EAST, true);
    set_button(joystick, SDL_GAMEPAD_BUTTON_EAST, false);
    poll_buttons(&input);
    gamepad_suspend(&input);
    assert(window_buttons(&input, window) == 0);

    move_stick(joystick, -16000, 0);
    assert(window_buttons(&input, window) == 0);
    move_stick(joystick, -22000, -23000);
    assert(SDL_GetGamepadAxis(input.device, SDL_GAMEPAD_AXIS_LEFTX) == -22000);
    assert(window_buttons(&input, window) == (LEFT | UP));
    gamepad_refresh(&input);
    move_stick(joystick, -16000, 0);
    assert(window_buttons(&input, window) == LEFT);
    move_stick(joystick, -10000, 0);
    assert(window_buttons(&input, window) == 0);

    move_stick(joystick, -22000, 22000);
    assert(window_buttons(&input, window) == (LEFT | DOWN));
    assert(SDL_SetJoystickVirtualButton(joystick, SDL_GAMEPAD_BUTTON_DPAD_RIGHT, true));
    assert(SDL_SetJoystickVirtualButton(joystick, SDL_GAMEPAD_BUTTON_EAST, true));
    SDL_UpdateJoysticks();
    assert(window_buttons(&input, window) == (RIGHT | DOWN | A));
    assert(SDL_SetJoystickVirtualButton(joystick, SDL_GAMEPAD_BUTTON_DPAD_UP, true));
    SDL_UpdateJoysticks();
    assert(window_buttons(&input, window) == (RIGHT | UP | A));
    assert(SDL_SetJoystickVirtualButton(joystick, SDL_GAMEPAD_BUTTON_DPAD_RIGHT, false));
    assert(SDL_SetJoystickVirtualButton(joystick, SDL_GAMEPAD_BUTTON_DPAD_UP, false));
    SDL_UpdateJoysticks();
    assert(window_buttons(&input, window) == (LEFT | DOWN | A));
    move_stick(joystick, 22000, 0);
    assert(window_buttons(&input, window) == (RIGHT | A));

    assert(SDL_HideWindow(window));
    SDL_PumpEvents();
    assert(SDL_GetKeyboardFocus() != window);
    assert(SDL_GetGamepadButton(input.device, SDL_GAMEPAD_BUTTON_EAST));
    assert(window_buttons(&input, window) == 0);
    assert(SDL_SetJoystickVirtualButton(joystick, SDL_GAMEPAD_BUTTON_DPAD_LEFT, true));
    SDL_UpdateJoysticks();
    assert(SDL_GetGamepadButton(input.device, SDL_GAMEPAD_BUTTON_DPAD_LEFT));
    assert(window_buttons(&input, window) == 0);

    assert(SDL_ShowWindow(window));
    SDL_PumpEvents();
    assert(SDL_GetKeyboardFocus() == window);
    assert(window_buttons(&input, window) == 0);
    set_button(joystick, SDL_GAMEPAD_BUTTON_EAST, false);
    set_button(joystick, SDL_GAMEPAD_BUTTON_EAST, true);
    assert(window_buttons(&input, window) == A);
    assert(SDL_SetJoystickVirtualButton(joystick, SDL_GAMEPAD_BUTTON_DPAD_LEFT, false));
    assert(SDL_SetJoystickVirtualButton(joystick, SDL_GAMEPAD_BUTTON_EAST, false));
    SDL_UpdateJoysticks();
    assert(window_buttons(&input, window) == 0);
    assert(SDL_SetJoystickVirtualButton(joystick, SDL_GAMEPAD_BUTTON_EAST, true));
    SDL_UpdateJoysticks();
    assert(window_buttons(&input, window) == A);
    move_stick(joystick, 0, 0);
    assert(window_buttons(&input, window) == A);
    move_stick(joystick, 22000, 0);
    assert(window_buttons(&input, window) == (RIGHT | A));

    assert(SDL_HideWindow(window));
    SDL_PumpEvents();
    move_stick(joystick, 0, 0);
    assert(window_buttons(&input, window) == 0);
    move_stick(joystick, 16000, 0);
    assert(window_buttons(&input, window) == 0);
    assert(SDL_ShowWindow(window));
    SDL_PumpEvents();
    assert(window_buttons(&input, window) == 0);
    move_stick(joystick, 22000, 0);
    assert(window_buttons(&input, window) == RIGHT);

    gamepad_suspend(&input);
    assert(window_buttons(&input, window) == 0);

    set_button(joystick, SDL_GAMEPAD_BUTTON_SOUTH, true);
    set_button(joystick, SDL_GAMEPAD_BUTTON_SOUTH, false);
    poll_buttons(&input);
    assert(input.pressed_button);
    assert(SDL_DetachVirtualJoystick(id));
    gamepad_refresh(&input);
    assert(!input.device || SDL_GetGamepadID(input.device) != id);
    assert(!input.pressed_button);
    gamepad_close(&input);
    assert(window_buttons(&input, window) == 0);
    SDL_DestroyWindow(window);
    SDL_Quit();
    puts("Gamepad taps, stick, D-pad, focus and disconnect passed");
}
