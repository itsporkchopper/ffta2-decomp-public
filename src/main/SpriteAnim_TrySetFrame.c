#include "types.h"

typedef struct { u8 pad[0x10]; u8 *commandData; } SpriteAnimFrameCommandResourceAccess;
typedef struct {
    SpriteAnimFrameCommandResourceAccess *animationEntry; u32 pieceTable; u8 *currentCommand; u8 pad[0x1c]; u16 loadedGraphicsId; u8 p2[6]; s8 nextCommandIndex; s8 currentCommandIndex; u16 commandElapsed; u16 commandDuration;
    u8 p3[0x44 - 0x36];
} SpriteAnimFrameSetLayerStateView;
typedef struct {
    u8 p0[0x10]; s32 directionLayerEntries[2][4]; SpriteAnimFrameSetLayerStateView layers[4]; u8 p2[0x142 - 0x30 - 4 * 0x44];
    u8 f142; u8 direction; u8 p3[0]; u32 animationFlags;
} SpriteAnimFrameSetAccess;

#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
s32 SpriteAnim_TrySetFrame(SpriteAnimFrameSetAccess *animation, s32 commandIndex, u8 direction)
{
    u32 layerIndex; s32 anyLayerChanged; s32 noLayersPresent; u32 directionBank = direction & 1;
    layerIndex = anyLayerChanged = 0;
    noLayersPresent = 1;
    goto cond;
body:
    if (animation->directionLayerEntries[directionBank][layerIndex] != -1) {
        SpriteAnimFrameSetLayerStateView *layerState;
        noLayersPresent = 0;
        layerState = &animation->layers[layerIndex];
        if (direction == animation->f142 && layerState->nextCommandIndex == commandIndex) {
            goto next;
        }
        animation->f142 = direction;
        animation->direction = direction;
        layerState->nextCommandIndex = (u8)commandIndex;
        layerState->currentCommandIndex = commandIndex;

        layerState->loadedGraphicsId = 0xffff;
        layerState->currentCommand = layerState->animationEntry->commandData + 4 + layerState->nextCommandIndex * 16;
        anyLayerChanged = 1;
        layerState->commandDuration = 0;
        layerState->commandElapsed = 0;
    }
next:
    layerIndex++;
cond:
    if (layerIndex < 4) goto body;
    if (anyLayerChanged != 0) {
        animation->animationFlags &= 0xffff9e7f;
    }
    return noLayersPresent == 0;
}
