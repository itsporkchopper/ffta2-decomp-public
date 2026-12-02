#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *, u32);

extern void UnitActor_CopyRenderInstance(u8 *, u32);
void UnitActor_CopyRenderInstanceByUnit(u32 unit, u32 outInstance)
{
    UnitActor_CopyRenderInstance(UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, unit), outInstance);
}
