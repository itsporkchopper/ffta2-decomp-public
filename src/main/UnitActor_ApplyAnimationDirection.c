#include "types.h"
extern u32 UnitActor_GetUnit(void);
extern BOOL Unit_UsesFixedSpriteFacing(u32);
extern void Unit_GetBattleSlotProperty(u32, u32);
extern void SpriteAnim_SetDirection(u8 *, u32);
typedef struct { u8 pad[0x10]; u8 *animation; } AnimationCacheEntryAccess;
void UnitActor_ApplyAnimationDirection(u32 actor, AnimationCacheEntryAccess *cacheEntry, u32 direction, u32 updateLogicalDirection)
{
    u32 unit = UnitActor_GetUnit();
    if (Unit_UsesFixedSpriteFacing(unit)) Unit_GetBattleSlotProperty(unit, 0x30);
    SpriteAnim_SetDirection(cacheEntry->animation, direction);
    if (updateLogicalDirection) cacheEntry->animation[0x142] = direction;
}
