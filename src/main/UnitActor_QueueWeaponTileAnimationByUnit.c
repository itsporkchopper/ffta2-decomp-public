#include "types.h"
extern u8 *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *a, s32 b);
extern void UnitActor_QueueWeaponTileAnimation(u8 *a0, u8 *a1, s32 a2, s32 a3);

void UnitActor_QueueWeaponTileAnimationByUnit(s32 unit, s32 targetTileX, s32 targetTileY)
{
    u8 *actor = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, unit);
    if (actor == 0) return;
    UnitActor_QueueWeaponTileAnimation(Battle_GetContext() + 0x1b8 + 0x9c00, actor, targetTileX, targetTileY);
}
