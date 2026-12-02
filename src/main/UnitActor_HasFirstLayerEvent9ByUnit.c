#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern u32 UnitActor_FindByUnit(u8 *actorManager, u32 unit);
extern u32 UnitActor_HasFirstLayerEvent9(UnitActor *actor);
s32 UnitActor_HasFirstLayerEvent9ByUnit(s32 unit)
{
    UnitActor *actor = (UnitActor *)UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, unit);
    if (actor == 0) return 0;
    return UnitActor_HasFirstLayerEvent9(actor);
}
