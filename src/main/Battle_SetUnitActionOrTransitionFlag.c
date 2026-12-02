#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
void Battle_SetUnitActionOrTransitionFlag(u32 x)
{
    BattleContext *battleContext = Battle_GetContext();
    battleContext->actorManager.frameSequenceState.unitActionOrTransitionFlag = (u8)x;
}
