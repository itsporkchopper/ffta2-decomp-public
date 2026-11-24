#include "types.h"

typedef struct UiObjectTreeAccess {
    u32 f0;
    struct UiObjectTreeAccess *parent;
    struct UiObjectTreeAccess *child[4];
    u8 count;
    u8 idx;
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
    s32 i, m;

    if (parentNode == 0) {
        return;
    }
    i = 0;
    goto cond;
body:
    if (childNode != parentNode->child[i]) goto next;
    goto chk;
shift:
    parentNode->child[i] = parentNode->child[i + 1];
    i++;
chk:
    m = parentNode->count - 1;
    if (i < m) goto shift;
    parentNode->child[m] = 0;
    parentNode->count = parentNode->count - 1;
    return;
next:
    i++;
cond:
    if (i < ((volatile UiObjectTreeAccess *)parentNode)->count) goto body;
}
