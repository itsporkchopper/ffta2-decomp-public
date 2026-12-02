#include <SDL3/SDL.h>
#include <assert.h>

#include "mouse_touch_sdl.h"

static void button(SDL_EventType type, Uint8 which, float x, float y)
{
    SDL_Event event = {.button = {.type = type, .button = which, .x = x, .y = y}};
    assert(SDL_PushEvent(&event));
}

static void motion(float x, float y)
{
    SDL_Event event = {.motion = {.type = SDL_EVENT_MOUSE_MOTION, .x = x, .y = y}};
    assert(SDL_PushEvent(&event));
}

static void drain(MouseTouch *touch)
{
    SDL_Event event;
    while (SDL_PollEvent(&event))
        mouse_touch_event(touch, &event);
}

static void check_presentation_changes(void)
{
    MouseTouch touch = {0};
    ScreenPresentation presented = {0};
    ScreenLayout layout = screen_layout_make(LAYOUT_STACKED, 0);
    ScreenPresentation frame = screen_presentation_make(&layout, 512, 768, 0);
    mouse_touch_present(&touch, &presented, &frame);
    button(SDL_EVENT_MOUSE_BUTTON_DOWN, SDL_BUTTON_LEFT, 200, 500);
    drain(&touch);

    float x, y;
    layout.screen[0].w -= 4;
    frame = screen_presentation_make(&layout, 512, 768, 0);
    mouse_touch_present(&touch, &presented, &frame);
    assert(mouse_touch_sample(&touch, &x, &y) && x == 200 && y == 500);

    layout.screen[1].x += 10;
    layout.screen[1].w -= 20;
    frame = screen_presentation_make(&layout, 512, 768, 0);
    mouse_touch_present(&touch, &presented, &frame);
    motion(201, 501);
    drain(&touch);
    assert(!mouse_touch_sample(&touch, &x, &y));
    assert(presented.layout.screen[1].x == layout.screen[1].x);

    button(SDL_EVENT_MOUSE_BUTTON_UP, SDL_BUTTON_LEFT, 201, 501);
    button(SDL_EVENT_MOUSE_BUTTON_DOWN, SDL_BUTTON_LEFT, 202, 502);
    drain(&touch);
    assert(mouse_touch_sample(&touch, &x, &y) && x == 202 && y == 502);

    button(SDL_EVENT_MOUSE_BUTTON_UP, SDL_BUTTON_LEFT, 202, 502);
    button(SDL_EVENT_MOUSE_BUTTON_DOWN, SDL_BUTTON_LEFT, 200, 500);
    button(SDL_EVENT_MOUSE_BUTTON_UP, SDL_BUTTON_LEFT, 200, 500);
    drain(&touch);
    frame = screen_presentation_make(&layout, 640, 960, 0);
    mouse_touch_present(&touch, &presented, &frame);
    assert(!mouse_touch_sample(&touch, &x, &y));

    layout = screen_layout_make(LAYOUT_BATTLE_WIDE, 1);
    frame = screen_presentation_make(&layout, 1280, 720, 1);
    mouse_touch_present(&touch, &presented, &frame);
    button(SDL_EVENT_MOUSE_BUTTON_DOWN, SDL_BUTTON_LEFT, 512, 320);
    drain(&touch);
    assert(mouse_touch_sample(&touch, &x, &y));
    frame = screen_presentation_make(&layout, 1280, 720, 2);
    mouse_touch_present(&touch, &presented, &frame);
    assert(!mouse_touch_sample(&touch, &x, &y));
}

int main(void)
{
    assert(SDL_Init(SDL_INIT_EVENTS));
    MouseTouch touch = {0};
    float x, y;

    button(SDL_EVENT_MOUSE_BUTTON_DOWN, SDL_BUTTON_LEFT, 20, 40);
    button(SDL_EVENT_MOUSE_BUTTON_UP, SDL_BUTTON_LEFT, 20, 40);
    motion(60, 80);
    drain(&touch);
    assert(mouse_touch_sample(&touch, &x, &y) && x == 20 && y == 40);
    assert(!mouse_touch_sample(&touch, &x, &y));

    button(SDL_EVENT_MOUSE_BUTTON_DOWN, SDL_BUTTON_RIGHT, 30, 50);
    drain(&touch);
    assert(!mouse_touch_sample(&touch, &x, &y));

    button(SDL_EVENT_MOUSE_BUTTON_DOWN, SDL_BUTTON_LEFT, 21, 41);
    motion(22, 42);
    drain(&touch);
    assert(mouse_touch_sample(&touch, &x, &y) && x == 22 && y == 42);
    assert(mouse_touch_sample(&touch, &x, &y) && x == 22 && y == 42);
    motion(23, 43);
    drain(&touch);
    assert(mouse_touch_sample(&touch, &x, &y) && x == 23 && y == 43);
    button(SDL_EVENT_MOUSE_BUTTON_UP, SDL_BUTTON_LEFT, 23, 43);
    drain(&touch);
    assert(!mouse_touch_sample(&touch, &x, &y));

    check_presentation_changes();
    SDL_Quit();
}
