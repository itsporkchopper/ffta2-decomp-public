#include "types.h"

typedef struct { u8 pad[0x1a]; u8 f1a : 4; } S;

extern S *func_0207b998(void);

s32 BattleVisual_FirstUnitResultHasMultiplePresentationSteps(void) {
    S *s = func_0207b998();
    if (s == 0) return 0;
    return s->f1a > 1;
}
