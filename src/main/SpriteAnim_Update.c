#include "types.h"

extern u32 SpriteAnim_ResolveDirectionBank(void *animation, u32 requestedBank);
extern u32 SpriteAnim_GetLayerResourceIds(void *animation, s32 layerIndex, u16 *resourceIdOut, u16 *animationIdOut);
extern u32 List_FindByKey(void *listHead, u32 entryKey);
extern s32 EventScript_GetNormalSpriteAnimationStepOverride(void);
extern u32 SpriteAnimLayer_Update(void *manager, void *layer, u32 a, u32 b, u32 flags, u32 paletteOverride, u32 skipResourceUpdates);

typedef struct {
    u8 pad[0x3dc0];
    void *animationEntries;
} SpriteAnimUpdateResourceCachePrefixView;

typedef struct {
    u8 pad[0x5fa0];
    SpriteAnimUpdateResourceCachePrefixView *resourceCache;
} SpriteAnimUpdateManagerPrefixView;

typedef struct {
    u8 pad[0x10];
    u32 directionLayerEntries[2][4];
    u8 pad2[0x140 - 0x30];
    s16 layerCount;
    u8 cachedDirection;
    u8 direction;
    u32 animationFlags;
    u8 pad3[0x14c - 0x148];
    u32 paletteOverrideAddress;
} SpriteAnimUpdateAnimationPrefixView;

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_loop_invariants off



void SpriteAnim_Update(SpriteAnimUpdateManagerPrefixView *manager, SpriteAnimUpdateAnimationPrefixView *animation)
{
    u32 flags = animation->animationFlags;
    u32 directionBank;
    s32 n2;
    u32 allLayersAtEnd;
    u32 layerIndex;
    u32 A;
    u32 layerUpdateFlags;
    u32 allLayerEntriesReady;
    u32 animationEntryAddress;
    u16 resourceId, animationId;
    u32 key;
    u32 layerUpdateResult;

    directionBank = SpriteAnim_ResolveDirectionBank(animation, animation->direction);
    if ((animation->animationFlags & 0x1000) == 0) {
        layerIndex = A = 0;
        allLayerEntriesReady = 1;
        goto lc;
    lb:
        animationEntryAddress = animation->directionLayerEntries[directionBank][layerIndex];
        if (animationEntryAddress == 0xffffffff) goto lnext;
        if (animationEntryAddress == 0) {
            SpriteAnim_GetLayerResourceIds(animation, A, &resourceId, &animationId);
            if ((s32)layerIndex > 0 && (animation->animationFlags & 0x20000000)) {
                key = ((animationId << 8) | ((directionBank & 3) << 4) | 1) | (resourceId << 16);
            } else {
                key = (layerIndex | ((animationId << 8) | ((directionBank & 3) << 4))) | (resourceId << 16);
            }
            animation->directionLayerEntries[directionBank][layerIndex] = (u32)List_FindByKey(manager->resourceCache->animationEntries, key);
            animationEntryAddress = animation->directionLayerEntries[directionBank][layerIndex];
            if (animationEntryAddress == 0) allLayerEntriesReady = 0;
        }
        if (animationEntryAddress != 0) {
            u8 *layerStorageBase = (u8 *)animation + A * 0x44;
            *(u32 *)(layerStorageBase + 0x30) = animationEntryAddress;
            *(u16 *)(layerStorageBase + 0x58) = 0xffff;
            layerStorageBase[0x5a] = 0xff;
        }
        A++;
    lnext:
        layerIndex++;
    lc:
        if (layerIndex < 4) goto lb;
        if (allLayerEntriesReady == 0) return;
        animation->animationFlags = (animation->animationFlags | 0x1000) & ~0x10000000;
    }
    if ((animation->animationFlags & 1) == 0) return;
    if (EventScript_GetNormalSpriteAnimationStepOverride() == 0 && (animation->animationFlags & 0x18000000) == 0x18000000) {
        goto done;
    }
    n2 = animation->layerCount;
    allLayersAtEnd = 1;
    if (n2 < 2) allLayersAtEnd = 1;
    layerIndex = 0;
    goto kc;
kb:
    layerUpdateFlags = flags;
    if (layerIndex != 0) layerUpdateFlags = layerUpdateFlags & ~0x20000;
    A = ((animation->animationFlags & 0xc000000) == 0x4000000) ? 1 : 0;
    if (EventScript_GetNormalSpriteAnimationStepOverride() != 0) A = 0;
again:
    layerUpdateResult = SpriteAnimLayer_Update(manager, (u8 *)animation + 0x30 + layerIndex * 0x44, (animation->animationFlags & 0x800) ? 1 : 0, (layerIndex == 0) ? 0 : (A, 1),
                        layerUpdateFlags | ((layerIndex == 0) ? 0x10000 : 0), (layerIndex != 0) ? 0 : animation->paletteOverrideAddress, A);
    if (A != 0) {
        A = 0;
        goto again;
    }
    if (layerIndex == 0 && (layerUpdateResult & 1)) {
        animation->animationFlags |= 0x100;
        animation->cachedDirection = animation->direction;
    }
    if ((layerUpdateResult & 2) == 0) allLayersAtEnd = 0;
    layerIndex++;
kc:
    if ((s32)layerIndex < animation->layerCount) goto kb;
    if (allLayersAtEnd != 0) animation->animationFlags |= 0x80;
done:
    animation->animationFlags ^= 0x10000000;
}
