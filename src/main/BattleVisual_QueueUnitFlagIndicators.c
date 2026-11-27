#include "types.h"

extern s32 BitArray_Test(void *a, s32 i);
extern void BattleVisual_QueueIndicatorAboveUnit(void *a, s32 i);

void BattleVisual_QueueUnitFlagIndicators(void *a, void *b, void *c) {
    s32 i = 0;
    goto cond;
body:
    if (BitArray_Test(a, i) != 0) {
        BattleVisual_QueueIndicatorAboveUnit((i == 0x13 || i == 0x3b) ? c : b, i + 0xd);
    }
    i++;
cond:
    if (i < 0x49) goto body;
}
