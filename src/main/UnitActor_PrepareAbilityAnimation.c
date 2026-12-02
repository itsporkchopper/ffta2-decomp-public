#include "ability_data.h"
#include "unit_actor.h"
typedef struct { u8 pad[0xc]; void (*yield)(s32); } TaskYieldPrefixView;
extern u32 UnitActor_ResolveActionAnimation(u8 *actor, s32 animationSelector, u32 itemId, s32 mode, u16 *layerResourceIdOut, u16 *layerAnimationIdOut);
extern u8 *UnitActor_GetUnit(u8 *actor);
extern u32 Unit_ResolveSpriteResource(u32 unit, s32 overrideFlag11);
extern void UnitActor_PreloadAnimation(u32 manager, u8 *actor, u32 animationId, s32 z);
extern void UnitActor_RequestCachedAnimationLayerChangeDefault(u32 manager, u8 *actor, s32 layerIndex, u32 cachedAnimationId, u32 replacementResourceId, u32 replacementAnimationId, s32 z);
extern void UnitActor_SetCachedAnimationLayerItemPaletteOffset(u8 *actor, u32 animationId, u32 itemId, s32 i, BOOL f);
u32 UnitActor_PrepareAbilityAnimation(u32 actorManager, u8 *unitActor, u32 itemId, s32 abilityId, s32 unused, s32 *animationLayerChangeIssuedOut, TaskYieldPrefixView *yieldTask)
{
    u16 layerResourceId;
    u16 layerAnimationId;
    u32 animationId = 0;
    AbilityEntryData *abilityEntry;
    *animationLayerChangeIssuedOut = 0;
    if (abilityId == 0) return 0xff;
    abilityEntry = AbilityEntry_GetData(abilityId);
    if (abilityEntry == 0) return 0xff;
    animationId = UnitActor_ResolveActionAnimation(unitActor, abilityEntry->castAnimationId, itemId, 1, &layerResourceId, &layerAnimationId);
    if (animationId == 0xff) return 0xff;
    if ((u16)(Unit_ResolveSpriteResource((u32)UnitActor_GetUnit(unitActor), 0) + 0xff86) <= 1) {
        if (animationId == 0x36) animationId = 7;
    }
    UnitActor_PreloadAnimation(actorManager, unitActor, animationId, 0);
    if (layerResourceId != 0) {
        UnitActor_RequestCachedAnimationLayerChangeDefault(actorManager, unitActor, 1, animationId, (u32)layerResourceId, (u32)layerAnimationId, 0);
        *animationLayerChangeIssuedOut = 1;
        yieldTask->yield(1);
    }
    if (itemId != 0 && layerResourceId != 0) {
        UnitActor_SetCachedAnimationLayerItemPaletteOffset(unitActor, animationId, itemId, 1, (((UnitActor *)unitActor)->flags & 4) != 0);
    }
    return animationId;
}
