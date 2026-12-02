#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern void *gBattleMapObjectSelectItemByCalculationArgumentFormat;
extern u32 BattleCalc_CallFunction(void *, u32, u32, void *, void *, void *, u32);
u16 BattleMapObject_SelectItemByCalculation(void *a, void *b)
{
    return BattleCalc_CallFunction(&Battle_GetContext()->calcRuntime, 4, 0x4001, &gBattleMapObjectSelectItemByCalculationArgumentFormat, a, b, 1);
}
