#include "types.h"

typedef struct P {
    struct P *next;
    u8 pad[0x3c - 4];
} P;

typedef struct {
    u8 pad[0x5fa4];
    P *activeAnimations;
} SpriteAnimFrameLoadManagerPrefixView;

typedef struct {
    u32 w[0x11];
} Ent;

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off

void SpriteAnim_OnFrameGraphicsLoaded(u32 completedGraphicsRequest, SpriteAnimFrameLoadManagerPrefixView *manager)
{
    s32 layerByteOffset;
    P *animation;
    u32 zeroValue;
    s32 layerIndex;
    animation = manager->activeAnimations;
    zeroValue = 0;
    goto co;
bo:
    layerIndex = zeroValue;
    goto ci;
bi:
    layerByteOffset = layerIndex * 0x44;
    layerIndex++;
    if (completedGraphicsRequest == *(u32 *)((u8 *)animation + 0x3c + layerByteOffset)) *(u32 *)((u8 *)animation + 0x3c + layerByteOffset) = zeroValue;
ci:
    if (layerIndex < *(s16 *)((u8 *)animation + 0x140)) goto bi;
    animation = animation->next;
co:
    if (animation != 0) goto bo;
}
