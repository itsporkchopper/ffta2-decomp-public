#ifndef PORT_LAUNCHER_SDL_H
#define PORT_LAUNCHER_SDL_H

#include <limits.h>

#include "gameplay_options.h"

typedef struct {
    char rom[PATH_MAX], save[PATH_MAX], mappings[PATH_MAX];
    char preferences[PATH_MAX], mods[PATH_MAX];
    int one_screen, volume, render_scale, wide_scale;
    GameplayOverrides gameplay;
} AppSettings;

/* Open the ROM and fetch persistent settings. Returns 1 when the picker is cancelled. */
int app_prepare(AppSettings *settings, const char *rom, const char *save, const char *mappings,
                int one_screen, int volume, int render_scale, int wide_scale);

int app_load_gameplay_settings(AppSettings *settings);
int app_save_gameplay_option(AppSettings *settings, unsigned id, int enabled);

#endif
