/* One-screen input: window pointer positions to canvas coordinates, and the
 * DS input a view asks for, delivered at the input latch. Views drive the
 * game only through DS buttons and touch at original DS coordinates. */
#ifndef PORT_UI_INPUT_H
#define PORT_UI_INPUT_H

#include "present_fit.h"

/* PX, PY in window pixels (not points). Returns 1 inside the canvas area. */
int ui_window_to_canvas(UiFit fit, float px, float py, float *cx, float *cy);

/* Hold KEYS (DS bits 0-9, X at 10, Y at 11) for FRAMES, then release for one
 * frame so the game sees the edge. Steps queue in order. */
void ui_inject_buttons(unsigned int keys, int frames);
/* Touch the DS bottom screen at X, Y for FRAMES, then lift for one frame. */
void ui_inject_touch(int x, int y, int frames);

typedef struct { unsigned int keys; int touching, x, y, active; } UiInjection;
/* At the input latch: the injection for this frame. SCENE identifies the
 * scene the request was made in; a change cancels what is queued. */
UiInjection ui_input_take(unsigned int scene);
/* The scene key requests are tied to (set by ui_vblank before views run). */
void ui_input_scene(unsigned int scene);
int ui_input_pending(void);

#endif
