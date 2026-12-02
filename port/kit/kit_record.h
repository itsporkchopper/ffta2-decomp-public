/* Recording a composition over time: an animated PNG (APNG) written a
 * frame at a time, so motion (window slides, cursors, banners, unit
 * sprites) can be reviewed without the game running. Any PNG reader shows
 * the first frame; browsers and most viewers play the animation. */
#ifndef PORT_KIT_RECORD_H
#define PORT_KIT_RECORD_H

#include "canvas.h"

typedef struct KitRecorder KitRecorder;

/* Start PATH: frames of W x H canvas pixels (1 .. UI_W by 1 .. UI_H) each
 * enlarged SCALE times (1-6, nearest pixel) and shown for TICKS sixtieths
 * of a second (1 or more). NULL on bad arguments or when the file cannot
 * be written. */
KitRecorder *kit_record_begin(const char *path, int w, int h, int scale, int ticks);
/* Append the W x H pixels of C at X, Y (the part off the canvas is
 * transparent). 0 on success. */
int kit_record_frame(KitRecorder *r, const Canvas *c, int x, int y);
/* Frames written so far. */
int kit_record_count(const KitRecorder *r);
/* Finish the file and free R. 0 when the file is complete: at least one
 * frame and no write failed. */
int kit_record_end(KitRecorder *r);

#endif
