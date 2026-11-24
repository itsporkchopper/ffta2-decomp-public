#include "types.h"
extern s32 BattleResult_GetOutcomeFlags();
extern s32 func_02070a7c(s32);
s32 func_02070abc(void)
{
    return func_02070a7c(BattleResult_GetOutcomeFlags());
}
