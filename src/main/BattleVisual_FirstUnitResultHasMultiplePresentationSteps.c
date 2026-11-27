#include "types.h"

typedef struct { u8 pad[0x1a]; u8 f1a : 4; } S;

extern S *Battle_GetPrimaryActionUnitList(void);

s32 BattleVisual_FirstUnitResultHasMultiplePresentationSteps(void) {
    S *s = Battle_GetPrimaryActionUnitList();
    if (s == 0) return 0;
    return s->f1a > 1;
}
