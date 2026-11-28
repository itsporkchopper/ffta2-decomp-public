#include "types.h"

extern BOOL SpriteResource_HasAnimationLayer(void *resourceCache, u32 resourceId, u32 animationId, s32 directionBank, s32 layerIndex);
extern void SpriteResource_ReleaseAnimation(void *resourceCache, s32 animationEntryAddress);
extern void SpriteResource_RequestAnimation(void *resourceCache, u32 resourceId, u32 animationId, u32 preloadFrameGraphics, u32 useAuxiliaryGraphicsBuffer);

typedef struct {
    u8 pad[0x5fa0];
    void *resourceCache;
} SpriteAnimResourceChangeManagerPrefixView;

typedef struct {
    u8 b[0x44];
} Slot;

typedef struct { u8 pad[0x28]; u16 loadedGraphicsId; u8 loadedPaletteIndex; u8 paletteIndexOffset; u16 overrideResourceId; u16 overrideAnimationId; u8 nextCommandIndex; u8 currentCommandIndex; u16 commandElapsed; u16 commandDuration; u8 pad36[0x44 - 0x36]; } SpriteAnimLayerResourceChangeView;
typedef struct {
    u8 pad[0x10];
    s32 animationEntrySlots[2][4];
    SpriteAnimLayerResourceChangeView layerStates[4];
    s16 layerCount;
    u8 pad3[2];
    u32 animationFlags;
} SpriteAnimationResourceChangePrefixView;

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off


u32 SpriteAnim_RequestLayerResourceChange(SpriteAnimResourceChangeManagerPrefixView *manager, SpriteAnimationResourceChangePrefixView *animation, u8 layerIndex, u16 resourceId, u16 animationId, u32 preloadFrameGraphics, u32 useAuxiliaryGraphicsBuffer)
{
    u32 all;
    u32 innerLayerIndex;
    u8 *s;
    s32 animationEntrySlotValue;
    u32 i;

    all = 1;
    i = 0;
    goto l1;
b1:
    if (SpriteResource_HasAnimationLayer(manager->resourceCache, resourceId, animationId, 0, i)) {
        if (resourceId != *(u16 *)((u8 *)animation + i * 0x44u + 0x5c)) {
            all = 0;
        }
    }
    i++;
l1:
    if (i < 4) goto b1;
    if (all != 0) return 1;
    i = 0;
    if ((animation->animationFlags & 0x20000000) == 0) {
        goto o2;
    b2o:
        innerLayerIndex = 0;
        goto i2;
    b2i:
        if (SpriteResource_HasAnimationLayer(manager->resourceCache, resourceId, animationId, i, innerLayerIndex)) {
            animationEntrySlotValue = animation->animationEntrySlots[i][innerLayerIndex];
            if (animationEntrySlotValue != -1) {
                if (animationEntrySlotValue == 0) {
                    animation->animationFlags &= ~0x1000;
                    return 0;
                }
            }
        }
        innerLayerIndex++;
    i2:
        if (innerLayerIndex < 4) goto b2i;
        i++;
    o2:
        if (i < 2) goto b2o;
        i = 0;
        goto o3;
    b3o:
        innerLayerIndex = 0;
        goto i3;
    b3i:
        if (SpriteResource_HasAnimationLayer(manager->resourceCache, resourceId, animationId, i, innerLayerIndex)) {
            animationEntrySlotValue = animation->animationEntrySlots[i][innerLayerIndex];
            if (animationEntrySlotValue != -1) {
                SpriteResource_ReleaseAnimation(manager->resourceCache, animationEntrySlotValue);
            }
            animation->animationEntrySlots[i][innerLayerIndex] = 0;
        }
        innerLayerIndex++;
    i3:
        if (innerLayerIndex < 4) goto b3i;
        i++;
    o3:
        if (i < 2) goto b3o;
    } else {
        i = 0;
        goto o4;
    b4:
        animationEntrySlotValue = animation->animationEntrySlots[i][layerIndex];
        if (animationEntrySlotValue != -1) {
            SpriteResource_ReleaseAnimation(manager->resourceCache, animationEntrySlotValue);
        }
        animation->animationEntrySlots[i][layerIndex] = 0;
        i++;
    o4:
        if (i < 2) goto b4;
    }
    all = 0;
    if ((animation->animationFlags & 0x20000000) == 0) {
        i = 0;
        goto o5;
    b5:
        if (SpriteResource_HasAnimationLayer(manager->resourceCache, resourceId, animationId, 0, i)) {
            s = (u8 *)animation + i * 0x44u;
            *(u16 *)(s + 0x58) = 0xffff;
            s[0x5a] = 0xff;
            s[0x5b] = 0;
            *(u16 *)(s + 0x5c) = resourceId;
            *(u16 *)(s + 0x5e) = animationId;
            s[0x60] = 0;
            *(u16 *)(s + 0x62) = 0;
            *(u16 *)(s + 0x64) = 0;
            animation->animationFlags |= 0x10000;
            all = i + 1;
        }
        i++;
    o5:
        if (i < 4) goto b5;
    } else {
        animation->layerStates[layerIndex].loadedGraphicsId = 0xffff;
        animation->layerStates[layerIndex].loadedPaletteIndex = 0xff;
        animation->layerStates[layerIndex].paletteIndexOffset = all;
        animation->layerStates[layerIndex].overrideResourceId = resourceId;
        animation->layerStates[layerIndex].overrideAnimationId = animationId;
        animation->layerStates[layerIndex].nextCommandIndex = all;
        animation->layerStates[layerIndex].commandElapsed = all;
        animation->layerStates[layerIndex].commandDuration = all;
        all = layerIndex + 1;
        animation->animationFlags |= 0x10000;
    }
    if (animation->layerCount < (s32)all) {
        animation->layerCount = (u8)all;
    }
    SpriteResource_RequestAnimation(manager->resourceCache, resourceId, animationId, preloadFrameGraphics, useAuxiliaryGraphicsBuffer);
    return 1;
}
