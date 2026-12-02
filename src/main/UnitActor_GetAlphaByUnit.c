#include "battle_context.h"
#include "unit_actor.h"
extern BattleContext *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *, u32);

u32 UnitActor_GetAlphaByUnit(u32 unit)
{
    UnitActor *actor = (UnitActor *)UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, unit);
    if (actor == 0) return 0;
    return actor->alpha;
}
