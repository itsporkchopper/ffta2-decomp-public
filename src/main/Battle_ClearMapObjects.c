#include "types.h"
extern u8 *Battle_GetContext(void);
extern void BattleMapObject_ClearAllEntries(u8 *a);

void Battle_ClearMapObjects(void)
{
    BattleMapObject_ClearAllEntries(Battle_GetContext() + 0x328 + 0xc400);
}
