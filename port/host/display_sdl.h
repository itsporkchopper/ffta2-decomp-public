/* The window (display_sdl.c): opened only with --window. */
#ifndef PORT_DISPLAY_SDL_H
#define PORT_DISPLAY_SDL_H

#include "launcher_sdl.h"

int display_open(int one_screen, unsigned int scale, unsigned int wide_scale, const char *mappings, int show_alert);
int display_open_check(unsigned int wide_scale); /* Metal device without a window */
int display_verify_picture(const unsigned char *rgb);
int display_capture_wide(unsigned char *rgb, unsigned int *width, unsigned int *height);
int display_capture_view(unsigned char *rgb, unsigned int width, unsigned int height);
void display_set_gameplay_settings(AppSettings *settings, GameplayOverrides cli);
/* At VBlank: present and pace the frame. Interactive mode also reads SDL input. */
int display_frame(int interactive, int fast_forward); /* -1 to quit, -2 on presentation failure */
void display_close(void);

#endif
