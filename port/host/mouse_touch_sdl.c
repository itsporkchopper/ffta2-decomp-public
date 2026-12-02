#include "mouse_touch_sdl.h"

void mouse_touch_event(MouseTouch *touch, const SDL_Event *event)
{
    switch (event->type) {
    case SDL_EVENT_MOUSE_BUTTON_DOWN:
        if (event->button.button == SDL_BUTTON_LEFT) {
            touch->held = true;
            touch->tap_pending = true;
            touch->x = event->button.x;
            touch->y = event->button.y;
        }
        break;
    case SDL_EVENT_MOUSE_BUTTON_UP:
        if (event->button.button == SDL_BUTTON_LEFT)
            touch->held = false;
        break;
    case SDL_EVENT_MOUSE_MOTION:
        if (touch->held) {
            touch->x = event->motion.x;
            touch->y = event->motion.y;
        }
        break;
    }
}

bool mouse_touch_sample(MouseTouch *touch, float *x, float *y)
{
    bool contact = touch->held || touch->tap_pending;
    touch->tap_pending = false;
    if (contact) {
        *x = touch->x;
        *y = touch->y;
    }
    return contact;
}

void mouse_touch_present(MouseTouch *touch, ScreenPresentation *presented,
                         const ScreenPresentation *frame)
{
    if (!screen_presentation_same_touch(presented, frame))
        *touch = (MouseTouch){0};
    *presented = *frame;
}
