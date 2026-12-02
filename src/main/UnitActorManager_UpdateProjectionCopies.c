#include "sprite_resource.h"
#include "unit_actor.h"

extern const s8 gUnitSixTileFootprintOffsets[];
extern void SpriteAnim_SetLayerPaletteAddress(u32, SpriteAnimation *, u32, u32);

#pragma opt_common_subs off
#pragma opt_strength_reduction off
#pragma opt_propagation off
#pragma opt_lifetimes off
void UnitActorManager_UpdateProjectionCopies(UnitActorManager *manager)
{
    UnitActor *sourceActor;
    SpriteInstance *projectionInstance;
    s32 projectionIndex;
    const s8 *footprintTileOffsets;
    if (manager->projectionInstances == 0 || (sourceActor = manager->projectionActor) == 0) return;
    projectionIndex = 0;
    footprintTileOffsets = gUnitSixTileFootprintOffsets;
    goto cond;
body:
    projectionInstance = (SpriteInstance *)((u8 *)manager->projectionInstances + projectionIndex * 0x54);
    { u16 worldXBits = sourceActor->worldXBits; u16 worldHeightBits = sourceActor->worldHeightBits; projectionInstance->worldXBits = worldXBits; projectionInstance->worldHeightBits = worldHeightBits; }
    projectionInstance->worldZBits = sourceActor->worldZBits;
    ((SpriteInstance *)((u8 *)manager->projectionInstances + projectionIndex * 0x54))->scaleX = sourceActor->scale0;
    ((SpriteInstance *)((u8 *)manager->projectionInstances + projectionIndex * 0x54))->scaleY = sourceActor->scale1;
    ((SpriteInstance *)((u8 *)manager->projectionInstances + projectionIndex * 0x54))->alpha = sourceActor->alpha;
    ((SpriteInstance *)((u8 *)manager->projectionInstances + projectionIndex * 0x54))->color = sourceActor->color;
    *(s16 *)((u8 *)&((SpriteInstance *)manager->projectionInstances)->worldX + projectionIndex * 0x54) +=
        footprintTileOffsets[projectionIndex * 2] * 32;
    *(s16 *)((u8 *)&((SpriteInstance *)manager->projectionInstances)->worldZ + projectionIndex * 0x54) +=
        footprintTileOffsets[projectionIndex * 2 + 1] * 32;
    ((SpriteInstance *)((u8 *)manager->projectionInstances + projectionIndex * 0x54))->flags = sourceActor->instanceFlags;
    if (sourceActor->animationEntry != 0 && manager->projectionAnimationEntries[projectionIndex] != 0) {
        SpriteAnim_SetLayerPaletteAddress(manager->spriteAnimManager, manager->projectionAnimationEntries[projectionIndex]->animation, 0, sourceActor->animationEntry->animation->layers[0].paletteAddress);
    }
    projectionIndex++;
cond:
    if (projectionIndex < 5) goto body;
}
