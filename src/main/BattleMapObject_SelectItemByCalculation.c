#include "types.h"
extern u8 *Battle_GetContext(void);
extern void *data_0211e628;
extern u32 BattleCalc_CallFunction(void *, u32, u32, void *, void *, void *, u32);
u16 BattleMapObject_SelectItemByCalculation(void *a, void *b)
{
    return BattleCalc_CallFunction(Battle_GetContext() + 0x6c + 0xc400, 4, 0x4001, &data_0211e628, a, b, 1);
}
