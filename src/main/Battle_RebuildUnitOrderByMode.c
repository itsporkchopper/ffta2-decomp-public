#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern void Battle_RebuildUnitOrderList(void *, s32);
void Battle_RebuildUnitOrderByMode(s32 rebuildMode)
{
    Battle_RebuildUnitOrderList(&Battle_GetContext()->actorManager, rebuildMode);
}
