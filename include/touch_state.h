#ifndef FFTA2_TOUCH_STATE_H
#define FFTA2_TOUCH_STATE_H

#include "types.h"

typedef struct {
    u16 sampleX, sampleY, sampleTouch, sampleValidity;
    u16 pressX, pressY, currentX, currentY;
    u8 enabled, contactState, suppressRelease, ignoreUntilRelease;
    u16 flags;
    s16 repeatCountdown;
} TouchState;

extern TouchState gTouch;

#endif
