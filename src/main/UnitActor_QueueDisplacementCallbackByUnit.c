#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *actorManager, s32 unit);
extern void UnitActor_QueueDisplacement(u8 *manager, u8 *actor, s32 targetTileX, s32 targetTileY, s32 e, s32 callbackAddress, s32 callbackContextAddress);

void UnitActor_QueueDisplacementCallbackByUnit(s32 unit, s32 targetTileX, s32 targetTileY, s32 callbackAddress, s32 callbackContextAddress)
{
    u8 *actor = UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, unit);
    if (actor == 0) return;
    UnitActor_QueueDisplacement((u8 *)&Battle_GetContext()->actorManager, actor, targetTileX, targetTileY, 0, callbackAddress, callbackContextAddress);
}
