#pragma opt_lifetimes off
#include "sprite_resource.h"

extern void *__alloca(u32 byteCount);
extern s32 EventScript_IsQueueActive(void);
extern u32 SpriteAnim_Draw(SpriteAnimation *animation, u32 polygonId, u32 positionUpdateArgument, u32 positionUpdateCallback, u32 useInstanceDepthTransform, u32 depthOffset, u32 updatePositions);
extern s32 SpriteAnim_DispatchPositionUpdate(SpriteAnimation *animation, u32 positionUpdateCallback, u32 positionUpdateArgument);
extern void MATH_QSort(void *base, u32 elementCount, u32 elementSize, void *compare, u32 z);
extern s32 SpriteAnim_CompareProjectedDepth(SpriteAnimation **firstAnimationSlot, SpriteAnimation **secondAnimationSlot);

void SpriteAnim_DrawAll(SpriteAnimManager *manager)
{
    u32 flags;
    s32 positionUpdateArgument;
    s32 updatePositionsWhileDrawing;
    SpriteAnimation *animation;
    u32 nextPolygonId;
    nextPolygonId = 5;
    flags = manager->managerFlags;
    positionUpdateArgument = (flags & 2) == 0;
    updatePositionsWhileDrawing = (flags & 8) == 0;
    if (EventScript_IsQueueActive() != 0) {
        updatePositionsWhileDrawing = 0;
    }
    if (updatePositionsWhileDrawing != 0) {
        animation = manager->activeAnimations;
        goto c1;
b1:
        nextPolygonId = SpriteAnim_Draw(animation, nextPolygonId, positionUpdateArgument, manager->positionUpdateCallback, 1, manager->depthOffset, updatePositionsWhileDrawing);
        animation = animation->next;
c1:
        if (animation != 0) goto b1;
    } else {
        SpriteAnimation **sortedAnimations = (SpriteAnimation **)__alloca(0x120);
        s32 sortedCount = 0;
        animation = manager->activeAnimations;
        goto c2;
b2:
        if (SpriteAnim_DispatchPositionUpdate(animation, manager->positionUpdateCallback, 1) != 0) {
            sortedAnimations[sortedCount++] = animation;
        }
        animation = animation->next;
c2:
        if (animation != 0) goto b2;
        if (sortedCount != 0) {
            MATH_QSort(sortedAnimations, sortedCount, 4, SpriteAnim_CompareProjectedDepth, 0);
        }
        sortedCount--;
        goto c3;
b3:
        nextPolygonId = SpriteAnim_Draw(sortedAnimations[sortedCount], nextPolygonId, positionUpdateArgument, manager->positionUpdateCallback, 1, manager->depthOffset, updatePositionsWhileDrawing);
        sortedCount--;
c3:
        if (sortedCount >= 0) goto b3;
    }
}
