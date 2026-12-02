#include "ability_data.h"
#include "unit_actor.h"
typedef struct { u8 pad[0xc]; void (*yield)(s32); } TaskYieldPrefixView;
extern u32 UnitActor_ResolveActionAnimation(u8 *actor, s32 animationSelector, u32 itemId, u8 mode, u16 *layerResourceIdOut, u16 *layerAnimationIdOut);
extern u8 *UnitActor_GetUnit(u8 *actor);
extern u32 Unit_ResolveSpriteResource(u32 unit, s32 overrideFlag11);
extern void UnitActor_PreloadAnimation(u32 manager, u8 *actor, u32 animationId, s32 z);
extern s32 UnitActor_RequestCachedAnimationLayerChangeDefault(u32 manager, u8 *actor, s32 layerIndex, u32 cachedAnimationId, u32 replacementResourceId, u32 replacementAnimationId, s32 z);
extern s32 UnitActor_RequestCachedAnimationLayerChange(u32 self, u8 *actor, s32 layerIndex, u32 cachedAnimationId, u32 replacementResourceId, u32 replacementAnimationId, s32 z, s32 y, s32 x);
extern void UnitActor_SetCachedAnimationLayerItemPaletteOffset(u8 *actor, u32 animationId, u32 itemId, s32 i, BOOL f);
u32 UnitActor_PrepareWeaponAnimationLayers(u32 actorManager, u8 *unitActor, u32 primaryItemId, u16 secondaryWeaponId, u16 abilityId, u8 animationVariant, s32 useSecondaryWeaponLayers, TaskYieldPrefixView *yieldTask)
{
    u16 resolvedLayerResourceId;
    u16 resolvedLayerAnimationId;
    u16 primaryLayerResourceId;
    u16 primaryLayerAnimationId;
    u32 animationId;
    s32 animationSelector;
    animationSelector = SystemData_GetAbilityVisualEntry(abilityId)->weaponAnimationOperation;
    if (animationSelector == 0xffff) {
        if (AbilityData_GetRecord(abilityId)->flags.bits.flag21 && useSecondaryWeaponLayers != 0) animationSelector = 0xfffd;
    }
    if (useSecondaryWeaponLayers != 0) {
        animationId = UnitActor_ResolveActionAnimation(unitActor, animationSelector, secondaryWeaponId, animationVariant, &resolvedLayerResourceId, &resolvedLayerAnimationId);
    } else {
        animationId = UnitActor_ResolveActionAnimation(unitActor, animationSelector, primaryItemId, animationVariant, &resolvedLayerResourceId, &resolvedLayerAnimationId);
    }
    if ((u16)(Unit_ResolveSpriteResource((u32)UnitActor_GetUnit(unitActor), 0) + 0xff86) <= 1) {
        if (animationId == 0x36) animationId = 7;
    }
    if (animationId == 0xff) goto end;
    UnitActor_PreloadAnimation(actorManager, unitActor, animationId, 0);
    if (primaryItemId == 0 || resolvedLayerResourceId == 0) goto end;
    if (useSecondaryWeaponLayers != 0) {
        UnitActor_ResolveActionAnimation(unitActor, animationSelector, primaryItemId, animationVariant, &primaryLayerResourceId, &primaryLayerAnimationId);
w1:
        if (UnitActor_RequestCachedAnimationLayerChange(actorManager, unitActor, 1, animationId, primaryLayerResourceId, primaryLayerAnimationId, 0, 1, 1) == 0) {
            yieldTask->yield(1);
            goto w1;
        }
        UnitActor_SetCachedAnimationLayerItemPaletteOffset(unitActor, animationId, primaryItemId, 1, (((UnitActor *)unitActor)->flags & 4) != 0);
        if (primaryLayerResourceId == resolvedLayerResourceId) goto end;
w2:
        if (UnitActor_RequestCachedAnimationLayerChange(actorManager, unitActor, 2, animationId, resolvedLayerResourceId, resolvedLayerAnimationId, 0, 1, 1) == 0) {
            yieldTask->yield(1);
            goto w2;
        }
        UnitActor_SetCachedAnimationLayerItemPaletteOffset(unitActor, animationId, secondaryWeaponId, 2, (((UnitActor *)unitActor)->flags & 4) != 0);
    } else {
w3:
        if (UnitActor_RequestCachedAnimationLayerChangeDefault(actorManager, unitActor, 1, animationId, resolvedLayerResourceId, resolvedLayerAnimationId, 0) == 0) {
            yieldTask->yield(1);
            goto w3;
        }
        UnitActor_SetCachedAnimationLayerItemPaletteOffset(unitActor, animationId, primaryItemId, 1, (((UnitActor *)unitActor)->flags & 4) != 0);
    }
end:
    return animationId;
}
