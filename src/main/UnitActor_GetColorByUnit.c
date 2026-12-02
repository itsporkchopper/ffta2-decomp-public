#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *, u32);

extern u32 UnitActor_GetColor(u8 *);
u32 UnitActor_GetColorByUnit(u32 unit)
{
    u8 *actor = UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, unit);
    if (actor == 0) return 0x7fff;
    return UnitActor_GetColor(actor);
}
