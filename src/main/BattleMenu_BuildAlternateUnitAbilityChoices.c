#include "types.h"
extern s32 BattleMenu_BuildAbilityChoicesByMode(u8 *self, u8 *a, u8 *b, s32 c);
extern u32 Unit_GetProperty(u32 a, s32 b);
s32 BattleMenu_BuildAlternateUnitAbilityChoices(u8 *self, u8 *a, u8 *b)
{
    u32 save = *(u32 *)(self + 0x7c);
    *(u32 *)(self + 0x7c) = *(u32 *)(self + 0x5b0);
    *(u16 *)(self + 0x7da) = Unit_GetProperty(*(u32 *)(self + 0x7c), 0x1f);
    *(u16 *)(self + 0x7dc) = Unit_GetProperty(*(u32 *)(self + 0x7c), 0x1d);
    BattleMenu_BuildAbilityChoicesByMode(self, a, b, 2);
    *(u32 *)(self + 0x7c) = save;
}
