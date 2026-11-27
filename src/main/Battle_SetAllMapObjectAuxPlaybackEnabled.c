#include "types.h"
extern u8 *Battle_GetContext(void);
extern void BattleMapObject_SetAllAuxPlaybackEnabled(void *, s32);
void Battle_SetAllMapObjectAuxPlaybackEnabled(s32 a)
{
    BattleMapObject_SetAllAuxPlaybackEnabled(Battle_GetContext() + 0x328 + 0xc400, a);
}
