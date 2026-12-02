#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *, u32);
extern void UnitActor_GetEffectiveRenderPositionByUnit(u32, u32);
extern u32 UnitActor_IsBelowFlaggedTileSurface(u8 *);
void UnitActor_GetEffectAttachmentPosition(u32 unit, s16 *positionOut)
{
    UnitActor_GetEffectiveRenderPositionByUnit(unit, (u32)positionOut);
    if (UnitActor_IsBelowFlaggedTileSurface(UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, unit)) != 0) {
        positionOut[1] = positionOut[1] - 8;
    }
}
