#include <assert.h>

#include "keyboard_sdl.h"

static void key_event(KeyboardInput *input, SDL_EventType type, SDL_Keycode key, bool repeat)
{
    SDL_KeyboardEvent event = {.type = type, .key = key, .repeat = repeat};
    keyboard_handle_event(input, &event);
}

static void check_select(SDL_Keycode first, SDL_Keycode second)
{
    const unsigned int select = 1u << 2, right = 1u << 4;
    KeyboardInput input = {0};
    key_event(&input, SDL_EVENT_KEY_DOWN, SDLK_RIGHT, false);
    key_event(&input, SDL_EVENT_KEY_DOWN, first, false);
    assert(keyboard_sample(&input) == (right | select));
    key_event(&input, SDL_EVENT_KEY_DOWN, second, false);
    assert(keyboard_sample(&input) == (right | select));
    key_event(&input, SDL_EVENT_KEY_UP, first, false);
    assert(keyboard_sample(&input) == (right | select));
    key_event(&input, SDL_EVENT_KEY_UP, second, false);
    assert(keyboard_sample(&input) == right);
}

static void check_taps(void)
{
    const unsigned int a = 1u << 0, right = 1u << 4;
    KeyboardInput input = {0};
    key_event(&input, SDL_EVENT_KEY_DOWN, SDLK_X, true);
    assert(keyboard_sample(&input) == 0);
    key_event(&input, SDL_EVENT_KEY_DOWN, SDLK_X, false);
    key_event(&input, SDL_EVENT_KEY_UP, SDLK_X, false);
    assert(keyboard_sample(&input) == a);
    assert(keyboard_sample(&input) == 0);

    key_event(&input, SDL_EVENT_KEY_DOWN, SDLK_LEFT, false);
    key_event(&input, SDL_EVENT_KEY_UP, SDLK_LEFT, false);
    key_event(&input, SDL_EVENT_KEY_DOWN, SDLK_RIGHT, false);
    key_event(&input, SDL_EVENT_KEY_UP, SDLK_RIGHT, false);
    assert(keyboard_sample(&input) == right);
    assert(keyboard_sample(&input) == 0);

    key_event(&input, SDL_EVENT_KEY_DOWN, SDLK_RIGHT, false);
    assert(keyboard_sample(&input) == right);
    key_event(&input, SDL_EVENT_KEY_DOWN, SDLK_X, false);
    key_event(&input, SDL_EVENT_KEY_UP, SDLK_X, false);
    assert(keyboard_sample(&input) == (right | a));
    assert(keyboard_sample(&input) == right);
    key_event(&input, SDL_EVENT_KEY_DOWN, SDLK_X, false);
    key_event(&input, SDL_EVENT_KEY_UP, SDLK_RIGHT, false);
    assert(keyboard_sample(&input) == a);
}

static void check_select_alias_preserves_held_state(void)
{
    const unsigned int select = 1u << 2, right = 1u << 4;
    KeyboardInput input = {0};
    key_event(&input, SDL_EVENT_KEY_DOWN, SDLK_RIGHT, false);
    key_event(&input, SDL_EVENT_KEY_DOWN, SDLK_RSHIFT, false);
    assert(keyboard_sample(&input) == (right | select));
    key_event(&input, SDL_EVENT_KEY_DOWN, SDLK_BACKSPACE, false);
    key_event(&input, SDL_EVENT_KEY_UP, SDLK_RIGHT, false);
    key_event(&input, SDL_EVENT_KEY_UP, SDLK_BACKSPACE, false);
    assert(keyboard_sample(&input) == select);
}

int main(void)
{
    check_select(SDLK_RSHIFT, SDLK_BACKSPACE);
    check_select(SDLK_BACKSPACE, SDLK_RSHIFT);
    check_taps();
    check_select_alias_preserves_held_state();
}
