#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern void BattleMapObject_SetAllAuxPlaybackEnabled(void *, s32);
void Battle_SetAllMapObjectAuxPlaybackEnabled(s32 enabled)
{
    BattleMapObject_SetAllAuxPlaybackEnabled(Battle_GetContext()->mapObjectManager, enabled);
}
