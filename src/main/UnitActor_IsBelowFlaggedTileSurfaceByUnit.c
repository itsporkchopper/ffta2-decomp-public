#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *actorManager, s32 unit);
extern s32 UnitActor_IsBelowFlaggedTileSurface(u8 *actor);

s32 UnitActor_IsBelowFlaggedTileSurfaceByUnit(s32 unit)
{
    u8 *unitActor = UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, unit);
    if (unitActor == 0) return 0;
    return UnitActor_IsBelowFlaggedTileSurface(unitActor);
}
