#include "types.h"
typedef struct { u8 pad[0x44]; u16 f44; } BattleCalcContext;
extern s32 BattleScript_IsRuntimeTaskAbsent(void *a);
BOOL BattleCalc_IsRuntimeReady(BattleCalcContext *calculationContext)
{
    if (calculationContext->f44 & 2) {
        if (BattleScript_IsRuntimeTaskAbsent((u8 *)calculationContext + 0x28) != 0) return 1;
    }
    return 0;
}
