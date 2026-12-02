#include "sprite_resource.h"
#pragma opt_common_subs off
#pragma opt_strength_reduction off

void SpriteAnim_SetDirection(SpriteAnimation *animation, u32 direction)
{
    u32 invalidPaletteIndex;
    u32 z;
    u32 layerByteOffset;
    s32 animationEntry;
    u32 layerIndex;
    invalidPaletteIndex = 0xff;
    layerIndex = 0;
    z = 0;
    animation->layerCount = 0;
    goto c;
b:
    animationEntry = animation->directionLayerEntries[direction & 1][layerIndex];
    if (animationEntry != SPRITE_ANIMATION_NO_LAYER) {
        if (animationEntry != 0) {
            animation->layers[animation->layerCount].animationEntry = (void *)animationEntry;
        }
        layerByteOffset = layerIndex * sizeof(SpriteAnimationLayer);
        ((SpriteAnimationLayer *)((u8 *)animation->layers + layerByteOffset))->nextCommandIndex = z;
        ((SpriteAnimationLayer *)((u8 *)animation->layers + layerByteOffset))->currentCommandIndex = z;
        ((SpriteAnimationLayer *)((u8 *)animation->layers + layerByteOffset))->commandElapsed = z;
        *(u16 *)((u8 *)&animation->layers->layerFlags + layerByteOffset) &= ~SPRITE_ANIMATION_LAYER_FLAG_NO_RESOURCE_UPDATES;
        ((SpriteAnimationLayer *)((u8 *)animation->layers + layerByteOffset))->commandDuration = z;
        ((SpriteAnimationLayer *)((u8 *)animation->layers + layerByteOffset))->loadedPaletteIndex = invalidPaletteIndex;
        ((SpriteAnimationLayer *)((u8 *)animation->layers + layerByteOffset))->loadedGraphicsId = 0xffff;
        animation->layerCount += 1;
    }
    layerIndex++;
c:
    if (layerIndex < SPRITE_ANIMATION_LAYER_COUNT) goto b;
    if (animation->direction == direction) return;
    animation->flags &= 0xffffae7f;
    animation->direction = direction;
}
