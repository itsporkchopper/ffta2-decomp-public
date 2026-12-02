#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *, u32);

extern u32 UnitActorManager_SetAlphaFactor(u8 *, u32);
u32 Battle_SetActorManagerAlphaFactor(u32 alphaFactor)
{
    return UnitActorManager_SetAlphaFactor((u8 *)&Battle_GetContext()->actorManager, alphaFactor);
}
