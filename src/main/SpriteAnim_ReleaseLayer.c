#include "sprite_resource.h"

extern void SpriteAnim_GetLayerResourceIds(SpriteAnimation *animation, s32 layerIndex, u16 *resourceIdOut, u16 *animationIdOut);
extern u8 *List_FindByKey(void *listHead, u32 entryKey);
extern void SpriteResource_ReleaseAnimation(void *resourceCache, u32 animationEntryAddress);
extern void SpriteResource_FreeGraphicsRequests(void *graphicsRequests);
extern void *List_Remove(void *listHead, void *node);
extern void FileEntry_Close(void *fileEntry);
extern void Mem_Free(void *allocation);
extern void MI_CpuCopy8(void *source, void *destination, u32 byteCount);
extern void SpriteAnim_FreeTextureRange(void *manager, u32 rangeStart);
extern void SpriteAnim_FreePaletteRange(void *manager, u32 rangeStart);

typedef void (*SpriteRangeFreeCallback)(u32);

typedef struct {
    u8 pad[0x3dc0];
    void *animationEntries;
    u8 pad2[0x3dd0 - 0x3dc4];
    void *pendingLoads;
} SpriteAnimLayerReleaseCachePrefixView;


typedef struct {
    u8 pad[8];
    s32 referenceCount;
    u8 pad2[0x14 - 0xc];
    void *fileEntry;
    void *graphicsRequests;
    u16 animationIds[0x20];
    s16 pendingAnimationCount;
    u8 pad3[2];
    void *animationEntries;
} SpriteAnimationLoadRequestReleasePrefixView;

#pragma opt_strength_reduction off
#pragma opt_common_subs off
void SpriteAnim_ReleaseLayer(SpriteAnimManager *manager, SpriteAnimation *animation, s32 layerIndex)
{
    u32 directionBank;
    u32 animationEntrySlotValue;
    u16 resourceId, animationId;
    u32 animationEntryKey;
    SpriteAnimationLoadRequestReleasePrefixView *pendingLoadRequest;
    s32 pendingAnimationIndex, pendingAnimationCount;
    u8 *animationEntry;
    u8 *textureSourceFieldBase;
    u32 layerByteOffset;
    u8 *t;
    u8 *paletteSourceFieldBase;

    directionBank = 0;
    goto oc;
ob:
    animationEntrySlotValue = ((s32 *)((u8 *)animation->directionLayerEntries + directionBank * sizeof(animation->directionLayerEntries[0])))[layerIndex];
    if (animationEntrySlotValue == 0xffffffff) goto onext;
    if (animationEntrySlotValue != 0) goto rel;
    SpriteAnim_GetLayerResourceIds(animation, layerIndex, &resourceId, &animationId);
    if (layerIndex > 0 && (animation->flags & SPRITE_ANIMATION_FLAG_SHARED_LAYER_KEY)) {
        animationEntryKey = ((animationId << 8) | ((directionBank & 3) << 4) | 1) | (resourceId << 16);
    } else {
        animationEntryKey = (layerIndex | ((animationId << 8) | ((directionBank & 3) << 4))) | (resourceId << 16);
    }
    ((s32 *)((u8 *)animation->directionLayerEntries + directionBank * sizeof(animation->directionLayerEntries[0])))[layerIndex] = (s32)List_FindByKey(manager->resourceCache->animationEntries, animationEntryKey);
    animationEntrySlotValue = ((s32 *)((u8 *)animation->directionLayerEntries + directionBank * sizeof(animation->directionLayerEntries[0])))[layerIndex];
    if (animationEntrySlotValue != 0) goto rel;
    pendingLoadRequest = (SpriteAnimationLoadRequestReleasePrefixView *)List_FindByKey(manager->resourceCache->pendingLoads, resourceId);
    if (pendingLoadRequest == 0) goto onext;
    pendingLoadRequest->referenceCount = pendingLoadRequest->referenceCount - 1;
    if (pendingLoadRequest->referenceCount > 0) goto more;
    SpriteResource_FreeGraphicsRequests(pendingLoadRequest->graphicsRequests);
    manager->resourceCache->pendingLoads = List_Remove(manager->resourceCache->pendingLoads, pendingLoadRequest);
    if (pendingLoadRequest->fileEntry != 0) {
        FileEntry_Close(pendingLoadRequest->fileEntry);
    }
    Mem_Free(pendingLoadRequest);
    goto onext;
more:
    pendingAnimationIndex = 0;
    goto mc;
mb:
    if (animation->animationId == pendingLoadRequest->animationIds[pendingAnimationIndex]) {
        MI_CpuCopy8(&pendingLoadRequest->animationIds[pendingAnimationIndex + 1], &pendingLoadRequest->animationIds[pendingAnimationIndex], (pendingAnimationCount - pendingAnimationIndex - 1) * 2);
        pendingLoadRequest->pendingAnimationCount = pendingLoadRequest->pendingAnimationCount - 1;
        goto onext;
    }
    animationEntry = List_FindByKey(pendingLoadRequest->animationEntries, resourceId);
    if (animationEntry != 0) {
        SpriteResource_ReleaseAnimation(manager->resourceCache, (u32)animationEntry);
    }
    pendingAnimationIndex++;
mc:
    pendingAnimationCount = pendingLoadRequest->pendingAnimationCount;
    if (pendingAnimationIndex < pendingAnimationCount) goto mb;
    animationEntry = 0;
    goto onext;
rel:
    SpriteResource_ReleaseAnimation(manager->resourceCache, animationEntrySlotValue);
onext:
    directionBank++;
oc:
    if (directionBank <= 1) goto ob;
    if (animation->layerCount <= layerIndex) return;
    textureSourceFieldBase = (u8 *)&animation->layers->textureSource;
    layerByteOffset = layerIndex * sizeof(SpriteAnimationLayer);
    ((SpriteAnimationLayer *)((u8 *)animation->layers + layerByteOffset))->overrideResourceId = 0xffff;
    if (*(u32 *)(textureSourceFieldBase + layerByteOffset) != 0) {
        if ((animation->flags & SPRITE_ANIMATION_FLAG_SHARED) == 0) {
            manager->freeTexture((void *)((SpriteAnimationLayer *)((u8 *)animation->layers + layerByteOffset))->textureAddress);
        } else {
            SpriteAnim_FreeTextureRange(manager, ((SpriteAnimationLayer *)((u8 *)animation->layers + layerByteOffset))->textureAddress);
        }
        *(u32 *)(textureSourceFieldBase + layerByteOffset) = 0;
    }
    paletteSourceFieldBase = (u8 *)&animation->layers->paletteSource;
    if (*(u32 *)(paletteSourceFieldBase + layerByteOffset) == 0) return;
    if ((animation->flags & SPRITE_ANIMATION_FLAG_SHARED) == 0) {
        manager->freePalette((void *)((SpriteAnimationLayer *)((u8 *)animation->layers + layerByteOffset))->paletteAddress);
    } else {
        SpriteAnim_FreePaletteRange(manager, ((SpriteAnimationLayer *)((u8 *)animation->layers + layerByteOffset))->paletteAddress);
    }
    *(u32 *)(paletteSourceFieldBase + layerByteOffset) = 0;
}
