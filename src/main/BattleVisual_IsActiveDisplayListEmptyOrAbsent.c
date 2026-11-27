#include "types.h"
extern u8 *Battle_GetContext(void);
extern s32 BattleVisual_IsActiveDisplayListEmpty(u8 *a);

s32 BattleVisual_IsActiveDisplayListEmptyOrAbsent(void)
{
    if (*(u8 **)(Battle_GetContext() + 0xc000 + 0x924) == 0) return 1;
    return BattleVisual_IsActiveDisplayListEmpty(*(u8 **)(Battle_GetContext() + 0xc000 + 0x924));
}
