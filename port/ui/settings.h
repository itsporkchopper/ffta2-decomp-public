/* The one-screen settings screen: every gameplay option in
 * port/runtime/gameplay_options.def by its group, with its saved state, a
 * description and keyboard, gamepad and pointer control. It replaces the
 * AppKit options panel (port/host/gameplay_overlay.m) in --screens wide
 * and behaves as it does: the host pauses the game while it is open, each
 * change is saved through the store (app_save_gameplay_option) and applies
 * the next time the app opens. It never touches game memory.
 * docs/native/views/settings.md. */
#ifndef PORT_UI_SETTINGS_H
#define PORT_UI_SETTINGS_H

#include "canvas.h"
#include "gameplay_options.h"
#include "view.h"

/* Save option ID as ENABLED; 0 on success (app_save_gameplay_option). */
typedef int (*SettingsSave)(void *context, unsigned id, int enabled);

typedef struct {
    GameplayOverrides saved;  /* Settings.plist as read on opening */
    GameplayOverrides cli;    /* this launch's command-line switches */
    SettingsSave save;
    void *context;
} SettingsStore;

void settings_open(const SettingsStore *store);
void settings_close(void);
int settings_is_open(void);
/* B, a click on Back, or settings_close: the host ends its loop. */
int settings_should_close(void);

/* UI_KEYS (DS key bits, one press each) and pointer events in canvas
 * coordinates. 1 when open (every event is the screen's). */
int settings_input(const UiEvent *event);
/* Draw the screen; UNDER (the paused view's canvas, or NULL) shows dimmed
 * behind it. */
void settings_build(Canvas *canvas, const Canvas *under);

/* The model, for the host and tests. */
enum { SETTINGS_STATUS_IDLE, SETTINGS_STATUS_SAVED, SETTINGS_STATUS_FAILED };
int settings_group(void);
int settings_row(void);
int settings_rows(int group);
/* The option on ROW of GROUP (the .def's order), or -1. */
int settings_option(int group, int row);
int settings_saved_on(unsigned id);
int settings_status(void);
/* One line on what option ID does (docs/native/README.md). */
const char *settings_description(unsigned id);

#endif
