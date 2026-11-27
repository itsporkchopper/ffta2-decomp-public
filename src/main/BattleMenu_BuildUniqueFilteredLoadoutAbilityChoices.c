#include "types.h"
extern s32 BattleMenu_BuildAbilityChoicesByMode(u8 *self, u8 *a, u8 *b, s32 c);
s32 BattleMenu_BuildUniqueFilteredLoadoutAbilityChoices(u8 *self, u8 *a, u8 *b)
{
    return BattleMenu_BuildAbilityChoicesByMode(self, a, b, 1);
}
