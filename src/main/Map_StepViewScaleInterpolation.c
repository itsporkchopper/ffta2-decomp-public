#include "types.h"
#pragma opt_propagation off
typedef struct { s16 h0; u8 p2[0x16]; s32 f18; s32 f : 1; } M;
extern const s16 gFxSinCosTable[];
extern s32 LineStepper_IsDone(void *);
extern void LineStepper_Step(void *);
extern void Map_SetViewScale(s32);
BOOL Map_StepViewScaleInterpolation(M *lineStepper)
{
    if (LineStepper_IsDone(lineStepper) != 0) return 1;
    LineStepper_Step(lineStepper);
    if (lineStepper->f != 0) {
        Map_SetViewScale(lineStepper->h0);
    } else {
        s32 t = gFxSinCosTable[((u16)lineStepper->h0 >> 4) * 2];
        Map_SetViewScale(0x1000 - ((u32)(lineStepper->f18 * t) >> 12));
    }
    return LineStepper_IsDone(lineStepper) != 0;
}
