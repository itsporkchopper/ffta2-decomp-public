#include "battle_context.h"
extern BattleControl gBattleControl;
#pragma opt_propagation off
void Battle_ReleaseContextCreationGate(u32 xlShadowRequested)
{
    u32 gateReleasedFlag = 1; gBattleControl.flags = gateReleasedFlag; if (xlShadowRequested != 0) { gBattleControl.flags = (gateReleasedFlag & 0xff) | 2; }
}
