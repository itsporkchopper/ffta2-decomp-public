#include "types.h"

typedef struct {
    u8 on;
    u8 flag : 1;
    u8 padf : 7;
    u16 f2;
    s16 f4;
    s16 f6;
} Slot;

typedef struct UiObjectSortAccess {
    u32 f0;
    struct UiObjectSortAccess *parent;
    struct UiObjectSortAccess *child[4];
    u8 count;
    u8 idx;
    u8 pad1a[0x48 - 0x1a];
    Slot slots[2];
    s32 f58;
    s32 f5c;
    s16 f60;
    u8 f62;
    u8 f63;
    u32 f64;
    s16 drawPriority;
    u8 pad6a[0x78 - 0x6a];
    u32 b0 : 1;
    u32 b1 : 1;
    u32 b2 : 1;
    u32 b3 : 1;
    u32 b4 : 1;
    u32 b5 : 1;
    u32 b6 : 1;
    u32 b7 : 1;
    u32 b8 : 1;
    u32 pad9 : 1;
    u32 busy : 1;
    u32 id : 8;
    u32 rest : 13;
} UiObjectSortAccess;

typedef struct { u32 a, b, c; } V3;

#pragma opt_strength_reduction off
void UiObj_SortChildrenByPriority(UiObjectSortAccess *parentNode)
{
    s32 z = 0;
    s32 j, m;

    if (parentNode == 0) {
        return;
    }
    m = parentNode->count - 1;
    goto co;
outer:
    j = z;
    goto ci;
inner:
    {
        UiObjectSortAccess **childWindow = (UiObjectSortAccess **)parentNode + j;
        UiObjectSortAccess *laterChild = childWindow[3];
        UiObjectSortAccess *earlierChild = childWindow[2];
        j++;
        if (earlierChild->drawPriority < laterChild->drawPriority) {
            childWindow[2] = laterChild;
            childWindow[3] = earlierChild;
        }
    }
ci:
    if (j < m) goto inner;
    m--;
co:
    if (m > 0) goto outer;
}
