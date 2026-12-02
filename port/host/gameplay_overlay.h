#ifndef PORT_GAMEPLAY_OVERLAY_H
#define PORT_GAMEPLAY_OVERLAY_H

#include <SDL3/SDL_video.h>

#include "launcher_sdl.h"

int gameplay_overlay_open(SDL_Window *window, AppSettings *settings, GameplayOverrides cli);
int gameplay_overlay_should_close(void);
void gameplay_overlay_close(void);

#endif
