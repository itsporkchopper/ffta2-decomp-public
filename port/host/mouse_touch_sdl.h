#ifndef PORT_MOUSE_TOUCH_SDL_H
#define PORT_MOUSE_TOUCH_SDL_H

#include <SDL3/SDL_events.h>

#include "layout.h"

typedef struct {
    bool held;
    bool tap_pending;
    float x, y;
} MouseTouch;

void mouse_touch_event(MouseTouch *touch, const SDL_Event *event);
bool mouse_touch_sample(MouseTouch *touch, float *x, float *y);
void mouse_touch_present(MouseTouch *touch, ScreenPresentation *presented,
                         const ScreenPresentation *frame);

#endif
