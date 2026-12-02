#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern void BattleMapObject_ClearAllEntries(u8 *mapObjectContext);

void Battle_ClearMapObjects(void)
{
    BattleMapObject_ClearAllEntries(Battle_GetContext()->mapObjectManager);
}
