/* Lift layers of a DS screen onto the canvas at one canvas pixel per DS
 * pixel, transparent where none of the chosen layers draws. */
#ifndef PORT_UI_LIFT_H
#define PORT_UI_LIFT_H

#include "canvas.h"
#include "gpu_compose.h"

enum { LIFT_BG0 = 1, LIFT_BG1 = 2, LIFT_BG2 = 4, LIFT_BG3 = 8, LIFT_OBJ = 16, LIFT_ALL = 31 };

/* SRC is in DS pixels of ENGINE's picture in FRAME (gpu2d_compose_frame in
 * the runtime); it lands with its top-left at X, Y. BG0 on engine A
 * carries the 3D layer when the line enables it. */
void lift_layers(Canvas *c, const ComposeFrame *frame, int engine, UiRect src, int x, int y, unsigned int mask);

/* The DS's backdrop colour for ENGINE's line Y, opaque. */
unsigned int lift_backdrop(const ComposeFrame *frame, int engine, int y);

#endif
