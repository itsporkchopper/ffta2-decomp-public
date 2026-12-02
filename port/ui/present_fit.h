/* Where the 640x360 canvas goes in a window of any size. */
#ifndef PORT_UI_PRESENT_FIT_H
#define PORT_UI_PRESENT_FIT_H

#include "canvas.h"

/* SCALE is the whole number of window pixels per canvas pixel; 0 means the
 * window is smaller than the canvas and AREA, which keeps 16:9, is reached
 * by area filtering. AREA is centred in the window. */
typedef struct { int scale; UiRect area; } UiFit;

UiFit ui_fit(int window_w, int window_h);

#endif
