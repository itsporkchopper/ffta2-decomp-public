#include "types.h"
extern s32 BattleResult_CalculateOutcomeFlags(void *, s32, s32);
s32 BattleResult_GetOutcomeFlags(void *a, s32 b)
{
    return BattleResult_CalculateOutcomeFlags(a, b, 0);
}
