#include "battle_context.h"
#include "battle_action.h"

extern BattleControl gBattleControl;

s32 Battle_CompareResultStepsByPreferredItem(BattleUnitResultStep *leftPresentation, BattleUnitResultStep *rightPresentation)
{
    u16 rightWeaponId = rightPresentation->weaponId;
    u16 leftWeaponId = leftPresentation->weaponId;
    if (leftWeaponId == rightWeaponId) return 0;
    if (leftWeaponId == gBattleControl.preferredItemId) return -1;
    if (rightWeaponId == gBattleControl.preferredItemId) return 1;
    return 0;
}
