#include "sprite_resource.h"

extern SpriteAnimation *SpriteAnim_FindFree(SpriteAnimation *animations);
extern void MI_CpuFill8(void *destination, s32 fillValue, s32 byteCount);
extern s32 SpriteResource_GetAnimationTableStride(void *animationTable);
extern BOOL SpriteResource_HasAnimationLayer(void *resourceCache, u32 resourceId, u32 animationId, s32 directionBank, s32 layerIndex);
extern void SpriteAnim_SetDirection(SpriteAnimation *animation, s32 direction);
extern void SpriteResource_RequestAnimation(void *resourceCache, u32 resourceId, u32 animationId, u32 flag, u32 useAuxiliaryGraphicsBuffer);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
SpriteAnimation *SpriteAnim_Create(SpriteAnimManager *manager, u32 resourceId, u32 animationId, u32 preloadFrameGraphics, u32 useAuxiliaryGraphicsBuffer)
{
    SpriteAnimation *animation;
    u32 i;
    u32 layerIndex;

    animation = SpriteAnim_FindFree(manager->animations);
    MI_CpuFill8(animation, 0, SPRITE_ANIMATION_SIZE);
    animation->flags = 0x8001;
    animation->resourceId = resourceId;
    animation->animationId = animationId;
    animation->cacheKey = animationId | (resourceId << 16);
    animation->referenceCount = animation->referenceCount + 1;
    SpriteResource_GetAnimationTableStride(manager->resourceCache->animationTable);
    i = 0;
    goto co;
bo:
    layerIndex = 0;
    goto ci;
bi:
    if (SpriteResource_HasAnimationLayer(manager->resourceCache, resourceId, animationId, i, layerIndex)) {
        animation->directionLayerEntries[i][layerIndex] = 0;
    } else {
        animation->directionLayerEntries[i][layerIndex] = SPRITE_ANIMATION_NO_LAYER;
    }
    layerIndex++;
ci:
    if (layerIndex < SPRITE_ANIMATION_LAYER_COUNT) goto bi;
    i++;
co:
    if (i < SPRITE_ANIMATION_DIRECTION_BANK_COUNT) goto bo;
    i = 0;
    goto ko;
kb:
    animation->layers[i].loadedGraphicsId = 0xffff;
    animation->layers[i].loadedPaletteIndex = 0xff;
    animation->layers[i].paletteIndexOffset = 0;
    animation->layers[i].overrideResourceId = 0xffff;
    animation->layers[i].nextCommandIndex = 0;
    animation->layers[i].currentCommandIndex = 0;
    animation->layers[i].commandElapsed = 0;
    animation->layers[i].commandDuration = 0;
    i++;
ko:
    if (i < SPRITE_ANIMATION_LAYER_COUNT) goto kb;
    SpriteAnim_SetDirection(animation, 0);
    SpriteResource_RequestAnimation(manager->resourceCache, resourceId, animationId, preloadFrameGraphics, useAuxiliaryGraphicsBuffer);
    return animation;
}
