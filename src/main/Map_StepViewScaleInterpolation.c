#include "types.h"
#pragma opt_propagation off
typedef struct { s16 h0; u8 p2[0x16]; s32 f18; s32 f : 1; } M;
extern s16 gFxSinCosFirstQuadrantView[];
extern s32 LineStepper_IsDone(void *);
extern void LineStepper_Step(void *);
extern void Map_SetViewScale(s32);
BOOL Map_StepViewScaleInterpolation(M *m)
{
    if (LineStepper_IsDone(m) != 0) return 1;
    LineStepper_Step(m);
    if (m->f != 0) {
        Map_SetViewScale(m->h0);
    } else {
        s32 t = gFxSinCosFirstQuadrantView[((u16)m->h0 >> 4) * 2];
        Map_SetViewScale(0x1000 - ((u32)(m->f18 * t) >> 12));
    }
    return LineStepper_IsDone(m) != 0;
}
