#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *actorManager, s32 unit);
extern void UnitActor_QueueWeaponTileAnimation(u8 *manager, u8 *actor, s32 targetTileX, s32 targetTileY);

void UnitActor_QueueWeaponTileAnimationByUnit(s32 unit, s32 targetTileX, s32 targetTileY)
{
    u8 *actor = UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, unit);
    if (actor == 0) return;
    UnitActor_QueueWeaponTileAnimation((u8 *)&Battle_GetContext()->actorManager, actor, targetTileX, targetTileY);
}
