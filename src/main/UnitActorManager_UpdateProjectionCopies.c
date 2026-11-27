#include "types.h"

typedef struct { u8 pad[0x4c]; u32 firstLayerPaletteAddress; } ProjectionCopyAnimationPalettePrefixView;
typedef struct { u8 pad[0x10]; ProjectionCopyAnimationPalettePrefixView *animation; } ProjectionCopyAnimationCacheEntryView;
typedef struct {
    u32 pad0[4];
    u32 drawFlags;
    u16 worldX;
    u16 worldHeight;
    u16 worldZ;
    u8 pad1a[0x30 - 0x1a];
    u32 scaleXFx12;
    u32 scaleYFx12;
    u8 pad38[6];
    u8 alpha;
    u8 pad3f[5];
    u16 vertexColorBgr555;
    u8 pad46[0x54 - 0x46];
} ProjectionCopySpriteInstanceView;
typedef struct {
    u8 pad[0x2c];
    u32 drawFlags;
    u16 worldX;
    u16 worldHeight;
    u16 worldZ;
    u8 pad36[0x4c - 0x36];
    u32 scaleXFx12;
    u32 scaleYFx12;
    u8 pad54[6];
    u8 alpha;
    u8 pad5b[5];
    u16 vertexColorBgr555;
    u8 pad62[0x74 - 0x62];
    ProjectionCopyAnimationCacheEntryView *animationEntry;
} ProjectionCopySourceActorPrefixView;
typedef struct { u8 pad[0x2000]; u8 pad2[0x5a4]; u32 spriteManagerAddress; ProjectionCopySourceActorPrefixView *projectionSourceActor; ProjectionCopySpriteInstanceView *projectionInstances; ProjectionCopyAnimationCacheEntryView **projectionAnimationEntries; } UnitActorProjectionCopyManagerPrefixView;

extern const s8 gUnitSixTileFootprintOffsets[];
extern void SpriteAnim_SetLayerPaletteAddress(u32, ProjectionCopyAnimationPalettePrefixView *, u32, u32);

#pragma opt_common_subs off
#pragma opt_strength_reduction off
#pragma opt_propagation off
#pragma opt_lifetimes off
void UnitActorManager_UpdateProjectionCopies(UnitActorProjectionCopyManagerPrefixView *manager)
{
    ProjectionCopySourceActorPrefixView *sourceActor;
    ProjectionCopySpriteInstanceView *projectionInstance;
    s32 projectionIndex;
    const s8 *footprintTileOffsets;
    if (manager->projectionInstances == 0 || (sourceActor = manager->projectionSourceActor) == 0) return;
    projectionIndex = 0;
    footprintTileOffsets = gUnitSixTileFootprintOffsets;
    goto cond;
body:
    projectionInstance = (ProjectionCopySpriteInstanceView *)((u8 *)manager->projectionInstances + projectionIndex * 0x54);
    { u16 worldXBits = sourceActor->worldX; u16 worldHeightBits = sourceActor->worldHeight; projectionInstance->worldX = worldXBits; projectionInstance->worldHeight = worldHeightBits; }
    projectionInstance->worldZ = sourceActor->worldZ;
    ((ProjectionCopySpriteInstanceView *)((u8 *)manager->projectionInstances + projectionIndex * 0x54))->scaleXFx12 = sourceActor->scaleXFx12;
    ((ProjectionCopySpriteInstanceView *)((u8 *)manager->projectionInstances + projectionIndex * 0x54))->scaleYFx12 = sourceActor->scaleYFx12;
    ((ProjectionCopySpriteInstanceView *)((u8 *)manager->projectionInstances + projectionIndex * 0x54))->alpha = sourceActor->alpha;
    ((ProjectionCopySpriteInstanceView *)((u8 *)manager->projectionInstances + projectionIndex * 0x54))->vertexColorBgr555 = sourceActor->vertexColorBgr555;
    *(s16 *)((u8 *)manager->projectionInstances + 0x14 + projectionIndex * 0x54) += footprintTileOffsets[projectionIndex * 2] << 5;
    *(s16 *)((u8 *)manager->projectionInstances + 0x18 + projectionIndex * 0x54) += footprintTileOffsets[projectionIndex * 2 + 1] << 5;
    ((ProjectionCopySpriteInstanceView *)((u8 *)manager->projectionInstances + projectionIndex * 0x54))->drawFlags = sourceActor->drawFlags;
    if (sourceActor->animationEntry != 0 && manager->projectionAnimationEntries[projectionIndex] != 0) {
        SpriteAnim_SetLayerPaletteAddress(manager->spriteManagerAddress, manager->projectionAnimationEntries[projectionIndex]->animation, 0, sourceActor->animationEntry->animation->firstLayerPaletteAddress);
    }
    projectionIndex++;
cond:
    if (projectionIndex < 5) goto body;
}
