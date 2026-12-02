#include "sprite_resource.h"

typedef struct { u8 pad[0x10]; u8 *commandData; } SpriteAnimFrameCommandResourceAccess;

#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
s32 SpriteAnim_TrySetFrame(SpriteAnimation *animation, s32 commandIndex, u8 direction)
{
    u32 layerIndex; s32 anyLayerChanged; s32 noLayersPresent; u32 directionBank = direction & 1;
    layerIndex = anyLayerChanged = 0;
    noLayersPresent = 1;
    goto cond;
body:
    if (animation->directionLayerEntries[directionBank][layerIndex] != SPRITE_ANIMATION_NO_LAYER) {
        SpriteAnimationLayer *layerState;
        noLayersPresent = 0;
        layerState = &animation->layers[layerIndex];
        if (direction == animation->displayDirection && layerState->nextCommandIndex == commandIndex) {
            goto next;
        }
        animation->displayDirection = direction;
        animation->direction = direction;
        layerState->nextCommandIndex = (u8)commandIndex;
        layerState->currentCommandIndex = commandIndex;

        layerState->loadedGraphicsId = 0xffff;
        layerState->currentCommand = ((SpriteAnimFrameCommandResourceAccess *)layerState->animationEntry)->commandData + 4 + layerState->nextCommandIndex * 16;
        anyLayerChanged = 1;
        layerState->commandDuration = 0;
        layerState->commandElapsed = 0;
    }
next:
    layerIndex++;
cond:
    if (layerIndex < SPRITE_ANIMATION_LAYER_COUNT) goto body;
    if (anyLayerChanged != 0) {
        animation->flags &= 0xffff9e7f;
    }
    return noLayersPresent == 0;
}
