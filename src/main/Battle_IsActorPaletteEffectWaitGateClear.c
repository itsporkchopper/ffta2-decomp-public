#include "battle_context.h"
extern BattleControl gBattleControl;
BOOL Battle_IsActorPaletteEffectWaitGateClear(void)
{
    return gBattleControl.actorPaletteEffectWaitCount == 0;
}
