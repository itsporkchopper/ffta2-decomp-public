#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *, u32);

u8 *UnitActor_GetRenderInstanceByUnit(u32 unit)
{
    u8 *actor = UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, unit);
    if (actor == 0) return 0;
    return actor + 0x1c;
}
