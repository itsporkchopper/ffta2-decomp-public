#include "ui_object.h"

typedef struct {
    u8 on;
    u8 flag : 1;
    u8 padf : 7;
    u16 f2;
    s16 f4;
    s16 f6;
} Slot;



typedef struct { u32 a, b, c; } V3;

#pragma opt_strength_reduction off
void UiObj_SortChildrenByPriority(UiObj *parentNode)
{
    s32 z = 0;
    s32 childIndex, lastUnsortedChildIndex;

    if (parentNode == 0) {
        return;
    }
    lastUnsortedChildIndex = parentNode->childCount - 1;
    goto co;
outer:
    childIndex = z;
    goto ci;
inner:
    {
        UiObj **childPairBase = (UiObj **)parentNode + childIndex;
        UiObj *laterChild = childPairBase[3];
        UiObj *earlierChild = childPairBase[2];
        childIndex++;
        if (earlierChild->drawPriority < laterChild->drawPriority) {
            childPairBase[2] = laterChild;
            childPairBase[3] = earlierChild;
        }
    }
ci:
    if (childIndex < lastUnsortedChildIndex) goto inner;
    lastUnsortedChildIndex--;
co:
    if (lastUnsortedChildIndex > 0) goto outer;
}
