#ifndef FFTA2_LINE_STEPPER_H
#define FFTA2_LINE_STEPPER_H

#include "types.h"
#include "assert_size.h"

/*
 * LineStepper: the 0x16-byte (11 s16) Bresenham stepper behind
 * LineStepper_Init, LineStepper_Step and LineStepper_IsDone (src/main/).
 * LineStepper_Init (LineStepper_Init.c:13-28) walks from (startX, startY) to
 * (endX, endY) in deltaY steps; each LineStepper_Step (LineStepper_Step.c:12-
 * 31) advances currentY by stepY and currentX by the error term. Users that
 * pass time as Y read currentX as the interpolated value (the menu entry
 * grid's scroll steppers, menu_widget_grid.h). Users clear one with a 0x16
 * fill (MenuWidget_HandleEntryGridMessage.c:84-85, spelled sizeof(LineStepper)
 * there; the ROM passes 0x16).
 *
 * LineStepper_InitYMajor/StepYMajor use a different record of s32 fields
 * (LineStepper_InitYMajor.c:2-7) and are not described here.
 */

#define LINE_STEPPER_SIZE 0x16

typedef struct LineStepper {
    s16 currentX;                   /* 0x00 LineStepper_Init.c:13, :27; LineStepper_Step.c:20, :31 */
    s16 currentY;                   /* 0x02 LineStepper_Init.c:14; LineStepper_Step.c:16 */
    s16 endX;                       /* 0x04 LineStepper_Init.c:15 */
    s16 endY;                       /* 0x06 LineStepper_Init.c:16 */
    s16 stepX;                      /* 0x08 +1 or -1 (LineStepper_Init.c:19) */
    s16 stepY;                      /* 0x0a +1 or -1 (LineStepper_Init.c:22) */
    s16 deltaX;                     /* 0x0c |endX - startX| (LineStepper_Init.c:17-19) */
    s16 deltaY;                     /* 0x0e |endY - startY| (LineStepper_Init.c:20-22) */
    s16 error;                      /* 0x10 LineStepper_Init.c:24; LineStepper_Step.c:17, :21, :30 */
    s16 halfDeltaY;                 /* 0x12 deltaY >> 1 (LineStepper_Init.c:23); LineStepper_Step.c:24-27 */
    s16 remainingSteps;             /* 0x14 LineStepper_Init.c:25; LineStepper_Step.c:12-15; LineStepper_IsDone.c:12 */
} LineStepper;
SYSTEM_DATA_ASSERT_SIZE(LineStepper, LINE_STEPPER_SIZE);

#endif
