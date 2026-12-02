#include "sprite_resource.h"

extern BOOL SpriteResource_HasAnimationLayer(void *resourceCache, u32 resourceId, u32 animationId, s32 directionBank, s32 layerIndex);
extern void SpriteResource_ReleaseAnimation(void *resourceCache, s32 animationEntryAddress);
extern void SpriteResource_RequestAnimation(void *resourceCache, u32 resourceId, u32 animationId, u32 preloadFrameGraphics, u32 useAuxiliaryGraphicsBuffer);


#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off


u32 SpriteAnim_RequestLayerResourceChange(SpriteAnimManager *manager, SpriteAnimation *animation, u8 layerIndex, u16 resourceId, u16 animationId, u32 preloadFrameGraphics, u32 useAuxiliaryGraphicsBuffer)
{
    u32 all;
    u32 innerLayerIndex;
    s32 animationEntrySlotValue;
    u32 i;

    all = 1;
    i = 0;
    goto l1;
b1:
    if (SpriteResource_HasAnimationLayer(manager->resourceCache, resourceId, animationId, 0, i)) {
        if (resourceId != animation->layers[i].overrideResourceId) {
            all = 0;
        }
    }
    i++;
l1:
    if (i < 4) goto b1;
    if (all != 0) return 1;
    i = 0;
    if ((animation->flags & SPRITE_ANIMATION_FLAG_SHARED_LAYER_KEY) == 0) {
        goto o2;
    b2o:
        innerLayerIndex = 0;
        goto i2;
    b2i:
        if (SpriteResource_HasAnimationLayer(manager->resourceCache, resourceId, animationId, i, innerLayerIndex)) {
            animationEntrySlotValue = animation->directionLayerEntries[i][innerLayerIndex];
            if (animationEntrySlotValue != SPRITE_ANIMATION_NO_LAYER) {
                if (animationEntrySlotValue == 0) {
                    animation->flags &= ~SPRITE_ANIMATION_FLAG_RESOURCES_READY;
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
            animationEntrySlotValue = animation->directionLayerEntries[i][innerLayerIndex];
            if (animationEntrySlotValue != SPRITE_ANIMATION_NO_LAYER) {
                SpriteResource_ReleaseAnimation(manager->resourceCache, animationEntrySlotValue);
            }
            animation->directionLayerEntries[i][innerLayerIndex] = 0;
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
        animationEntrySlotValue = animation->directionLayerEntries[i][layerIndex];
        if (animationEntrySlotValue != SPRITE_ANIMATION_NO_LAYER) {
            SpriteResource_ReleaseAnimation(manager->resourceCache, animationEntrySlotValue);
        }
        animation->directionLayerEntries[i][layerIndex] = 0;
        i++;
    o4:
        if (i < 2) goto b4;
    }
    all = 0;
    if ((animation->flags & SPRITE_ANIMATION_FLAG_SHARED_LAYER_KEY) == 0) {
        i = 0;
        goto o5;
    b5:
        if (SpriteResource_HasAnimationLayer(manager->resourceCache, resourceId, animationId, 0, i)) {
            animation->layers[i].loadedGraphicsId = 0xffff;
            animation->layers[i].loadedPaletteIndex = 0xff;
            animation->layers[i].paletteIndexOffset = 0;
            animation->layers[i].overrideResourceId = resourceId;
            animation->layers[i].overrideAnimationId = animationId;
            animation->layers[i].nextCommandIndex = 0;
            animation->layers[i].commandElapsed = 0;
            animation->layers[i].commandDuration = 0;
            animation->flags |= SPRITE_ANIMATION_FLAG_LAYER_PALETTES;
            all = i + 1;
        }
        i++;
    o5:
        if (i < 4) goto b5;
    } else {
        animation->layers[layerIndex].loadedGraphicsId = 0xffff;
        animation->layers[layerIndex].loadedPaletteIndex = 0xff;
        animation->layers[layerIndex].paletteIndexOffset = all;
        animation->layers[layerIndex].overrideResourceId = resourceId;
        animation->layers[layerIndex].overrideAnimationId = animationId;
        animation->layers[layerIndex].nextCommandIndex = all;
        animation->layers[layerIndex].commandElapsed = all;
        animation->layers[layerIndex].commandDuration = all;
        all = layerIndex + 1;
        animation->flags |= SPRITE_ANIMATION_FLAG_LAYER_PALETTES;
    }
    if (animation->layerCount < (s32)all) {
        animation->layerCount = (u8)all;
    }
    SpriteResource_RequestAnimation(manager->resourceCache, resourceId, animationId, preloadFrameGraphics, useAuxiliaryGraphicsBuffer);
    return 1;
}
