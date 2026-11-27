#include "types.h"
typedef struct { u32 a, b, c, d; } V4;
extern V4 gBattleMenuChoiceResult;
extern void MI_CpuFill8(void *p, s32 v, s32 n);
void BattleMenu_SetChoiceResult(V4 *p)
{
    if (p == 0) { MI_CpuFill8(&gBattleMenuChoiceResult, 0, 16); return; }
    gBattleMenuChoiceResult = *p;
}
