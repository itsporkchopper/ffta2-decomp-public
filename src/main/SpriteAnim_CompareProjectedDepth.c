#include "types.h"

typedef struct { u8 p0[0x14]; s16 worldX; u8 p1[2]; s16 worldZ; u8 p2[0x0a]; s16 projectedDepth; } SpriteAnimDepthCompareInstancePrefixView;
typedef struct { u8 p[0x150]; SpriteAnimDepthCompareInstancePrefixView *instances; } SpriteAnimDepthCompareAnimationPrefixView;

s32 SpriteAnim_CompareProjectedDepth(SpriteAnimDepthCompareAnimationPrefixView **firstAnimSlot, SpriteAnimDepthCompareAnimationPrefixView **secondAnimSlot)
{
    SpriteAnimDepthCompareAnimationPrefixView *firstAnimation = *firstAnimSlot;
    SpriteAnimDepthCompareAnimationPrefixView *secondAnimation = *secondAnimSlot;
    s32 worldSumDelta;
    SpriteAnimDepthCompareInstancePrefixView *secondInstance, *firstInstance;
    secondInstance = secondAnimation->instances;
    firstInstance = firstAnimation->instances;
    if (firstInstance == secondInstance) return 0;
    if (firstInstance == 0) return -1;
    if (secondInstance == 0) return 1;
    if (firstInstance->projectedDepth < secondInstance->projectedDepth) return -1;
    if (firstInstance->projectedDepth > secondInstance->projectedDepth) return 1;
    worldSumDelta = (firstInstance->worldX - secondInstance->worldX) + (firstInstance->worldZ - secondInstance->worldZ);
    if (worldSumDelta > 0) {
        firstInstance->projectedDepth = firstInstance->projectedDepth + 1;
        return -1;
    }
    if (worldSumDelta < 0) {
        firstInstance->projectedDepth = firstInstance->projectedDepth - 1;
        return 1;
    }
    if (firstAnimation < secondAnimation) return 1;
    return -(firstAnimation > secondAnimation);
}
