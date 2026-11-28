#include "types.h"

typedef struct UiObjectTreeAccess {
    u32 f0;
    struct UiObjectTreeAccess *parent;
    struct UiObjectTreeAccess *child[4];
    u8 childCount;
    u8 traversalChildIndex;
    u8 pad1a[0x78 - 0x1a];
    u32 b0 : 1;
    u32 b1 : 1;
    u32 b2 : 1;
    u32 b3 : 1;
    u32 b4 : 1;
    u32 b5 : 1;
    u32 b6 : 1;
    u32 b7 : 1;
    u32 pad8 : 2;
    u32 busy : 1;
    u32 id : 8;
    u32 rest : 13;
} UiObjectTreeAccess;

void UiObj_RemoveChildEntry(UiObjectTreeAccess *parentNode, UiObjectTreeAccess *childNode)
{
    s32 childIndex, lastChildIndex;

    if (parentNode == 0) {
        return;
    }
    childIndex = 0;
    goto cond;
body:
    if (childNode != parentNode->child[childIndex]) goto next;
    goto chk;
shift:
    parentNode->child[childIndex] = parentNode->child[childIndex + 1];
    childIndex++;
chk:
    lastChildIndex = parentNode->childCount - 1;
    if (childIndex < lastChildIndex) goto shift;
    parentNode->child[lastChildIndex] = 0;
    parentNode->childCount = parentNode->childCount - 1;
    return;
next:
    childIndex++;
cond:
    if (childIndex < ((volatile UiObjectTreeAccess *)parentNode)->childCount) goto body;
}
