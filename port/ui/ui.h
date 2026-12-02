/* The one-screen UI frame: classify the scene, pick a view, build the
 * canvas. Called every VBlank in --screens wide, windowed or headless, so
 * replays exercise the same reads as play. */
#ifndef PORT_UI_UI_H
#define PORT_UI_UI_H

#include "canvas.h"
#include "scene.h"
#include "view.h"

void ui_vblank(unsigned long long frame);
unsigned long long ui_frame(void); /* the physical frame of the last ui_vblank */
const SceneState *ui_scene(void);
Canvas *ui_canvas(void);
const ViewFrame *ui_view_frame(void);
/* The widened 3D list for the active view, without HUD-scope polygons.
 * Without a view the stock one-screen layout decides (main.c). */
int ui_wide_list_wanted(void);
int ui_wide_keeps_hud(void);
int ui_wide_keeps_2d(void);
/* --layout-check: frames per sub-state built by a view and by the fallback. */
unsigned long long ui_view_frames(UiSub sub);
unsigned long long ui_fallback_frames(UiSub sub);
void ui_report(void);
/* Hand a pointer or key event to the active view (canvas coordinates),
 * or to the settings screen while it is open. */
int ui_input_event(const UiEvent *event);
/* The settings screen (settings.h): redraw it over the last view's canvas;
 * whether there is a canvas to present (a view or the screen); the canvas
 * to present (the screen's while it is open, else the view's). */
void ui_settings_refresh(void);
int ui_presenting(void);
const Canvas *ui_present_canvas(void);

#endif
