#include "sprite_resource.h"
#include "sprite_instance.h"

s32 SpriteAnim_CompareProjectedDepth(SpriteAnimation **firstAnimSlot, SpriteAnimation **secondAnimSlot)
{
    SpriteAnimation *firstAnimation = *firstAnimSlot;
    SpriteAnimation *secondAnimation = *secondAnimSlot;
    s32 worldSumDelta;
    SpriteInstance *secondInstance, *firstInstance;
    secondInstance = secondAnimation->instances;
    firstInstance = firstAnimation->instances;
    if (firstInstance == secondInstance) return 0;
    if (firstInstance == 0) return -1;
    if (secondInstance == 0) return 1;
    if (firstInstance->projectedZ < secondInstance->projectedZ) return -1;
    if (firstInstance->projectedZ > secondInstance->projectedZ) return 1;
    worldSumDelta = (firstInstance->worldX - secondInstance->worldX) + (firstInstance->worldZ - secondInstance->worldZ);
    if (worldSumDelta > 0) {
        firstInstance->projectedZ = firstInstance->projectedZ + 1;
        return -1;
    }
    if (worldSumDelta < 0) {
        firstInstance->projectedZ = firstInstance->projectedZ - 1;
        return 1;
    }
    if (firstAnimation < secondAnimation) return 1;
    return -(firstAnimation > secondAnimation);
}
