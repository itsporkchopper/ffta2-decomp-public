#pragma opt_lifetimes off
#include "types.h"

typedef struct SpriteAnimDrawListNodeView { struct SpriteAnimDrawListNodeView *next; } SpriteAnimDrawListNodeView;
typedef struct {
    u8 pad[0x5fa4]; SpriteAnimDrawListNodeView *activeAnimations; u32 managerFlags; u8 p1[8]; u32 positionUpdateCallback; u8 p2[0x10]; u32 depthOffset;
} SpriteAnimManagerDrawPrefixView;

extern void *__alloca(u32 byteCount);
extern s32 EventScript_IsQueueActive(void);
extern u32 SpriteAnim_Draw(SpriteAnimDrawListNodeView *animation, u32 polygonId, u32 positionUpdateArgument, u32 positionUpdateCallback, u32 useInstanceDepthTransform, u32 depthOffset, u32 updatePositions);
extern s32 SpriteAnim_DispatchPositionUpdate(SpriteAnimDrawListNodeView *animation, u32 positionUpdateCallback, u32 positionUpdateArgument);
extern void MATH_QSort(void *base, u32 elementCount, u32 elementSize, void *compare, u32 z);
extern s32 SpriteAnim_CompareProjectedDepth(void *firstAnimationSlot, void *secondAnimationSlot);

void SpriteAnim_DrawAll(SpriteAnimManagerDrawPrefixView *manager)
{
    u32 flags;
    s32 positionUpdateArgument;
    s32 updatePositionsWhileDrawing;
    SpriteAnimDrawListNodeView *animation;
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
        SpriteAnimDrawListNodeView **sortedAnimations = (SpriteAnimDrawListNodeView **)__alloca(0x120);
        s32 cnt = 0;
        animation = manager->activeAnimations;
        goto c2;
b2:
        if (SpriteAnim_DispatchPositionUpdate(animation, manager->positionUpdateCallback, 1) != 0) {
            sortedAnimations[cnt++] = animation;
        }
        animation = animation->next;
c2:
        if (animation != 0) goto b2;
        if (cnt != 0) {
            MATH_QSort(sortedAnimations, cnt, 4, SpriteAnim_CompareProjectedDepth, 0);
        }
        cnt--;
        goto c3;
b3:
        nextPolygonId = SpriteAnim_Draw(sortedAnimations[cnt], nextPolygonId, positionUpdateArgument, manager->positionUpdateCallback, 1, manager->depthOffset, updatePositionsWhileDrawing);
        cnt--;
c3:
        if (cnt >= 0) goto b3;
    }
}
