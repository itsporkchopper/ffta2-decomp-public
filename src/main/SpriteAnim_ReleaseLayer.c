#include "types.h"

extern u32 SpriteAnim_GetLayerResourceIds(void *animation, s32 layerIndex, u16 *resourceIdOut, u16 *animationIdOut);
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
    u8 pad[0x5fa0];
    SpriteAnimLayerReleaseCachePrefixView *resourceCache;
} SpriteAnimLayerReleaseManagerPrefixView;

typedef struct {
    u8 pad[0x10];
    u32 animationEntrySlots[8];
    u8 pad2[0x140 - 0x30];
    s16 layerCount;
    u8 pad3[0x144 - 0x142];
    u32 animationFlags;
} SpriteAnimationLayerReleasePrefixView;

typedef struct {
    u8 pad[8];
    s32 f8;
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
void SpriteAnim_ReleaseLayer(SpriteAnimLayerReleaseManagerPrefixView *manager, SpriteAnimationLayerReleasePrefixView *animation, s32 layerIndex)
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
    u8 *q;
    u8 *t;
    u8 *paletteSourceFieldBase;

    directionBank = 0;
    goto oc;
ob:
    animationEntrySlotValue = *(u32 *)((u8 *)animation + directionBank * 16 + layerIndex * 4 + 0x10);
    if (animationEntrySlotValue == 0xffffffff) goto onext;
    if (animationEntrySlotValue != 0) goto rel;
    SpriteAnim_GetLayerResourceIds(animation, layerIndex, &resourceId, &animationId);
    if (layerIndex > 0 && (animation->animationFlags & 0x20000000)) {
        animationEntryKey = ((animationId << 8) | ((directionBank & 3) << 4) | 1) | (resourceId << 16);
    } else {
        animationEntryKey = (layerIndex | ((animationId << 8) | ((directionBank & 3) << 4))) | (resourceId << 16);
    }
    *(u32 *)((u8 *)animation + directionBank * 16 + layerIndex * 4 + 0x10) = (u32)List_FindByKey(manager->resourceCache->animationEntries, animationEntryKey);
    animationEntrySlotValue = *(u32 *)((u8 *)animation + directionBank * 16 + layerIndex * 4 + 0x10);
    if (animationEntrySlotValue != 0) goto rel;
    pendingLoadRequest = (SpriteAnimationLoadRequestReleasePrefixView *)List_FindByKey(manager->resourceCache->pendingLoads, resourceId);
    if (pendingLoadRequest == 0) goto onext;
    pendingLoadRequest->f8 = pendingLoadRequest->f8 - 1;
    if (pendingLoadRequest->f8 > 0) goto more;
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
    if (*(u16 *)((u8 *)animation + 0x14a) == pendingLoadRequest->animationIds[pendingAnimationIndex]) {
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
    textureSourceFieldBase = (u8 *)animation + 0x44;
    layerByteOffset = layerIndex * 0x44;
    q = (u8 *)animation + layerByteOffset;
    *(u16 *)(q + 0x5c) = 0xffff;
    if (*(u32 *)(textureSourceFieldBase + layerByteOffset) != 0) {
        if ((animation->animationFlags & 0x100000) == 0) {
            (*(SpriteRangeFreeCallback *)((u8 *)manager + 0x5fc0))(*(u32 *)(q + 0x40));
        } else {
            SpriteAnim_FreeTextureRange(manager, *(u32 *)(q + 0x40));
        }
        *(u32 *)(textureSourceFieldBase + layerByteOffset) = 0;
    }
    paletteSourceFieldBase = (u8 *)animation + 0x50;
    if (*(u32 *)(paletteSourceFieldBase + layerByteOffset) == 0) return;
    if ((animation->animationFlags & 0x100000) == 0) {
        (*(SpriteRangeFreeCallback *)((u8 *)manager + 0x5fc4))(*(u32 *)((u8 *)animation + layerByteOffset + 0x4c));
    } else {
        SpriteAnim_FreePaletteRange(manager, *(u32 *)((u8 *)animation + layerByteOffset + 0x4c));
    }
    *(u32 *)(paletteSourceFieldBase + layerByteOffset) = 0;
}
