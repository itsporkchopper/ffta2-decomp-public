#include "types.h"

typedef struct UiObjectTreeAccess {
    u32 f0;
    struct UiObjectTreeAccess *parent;
    struct UiObjectTreeAccess *child[4];
    u8 count;
    u8 idx;
    u8 pad1a[0x78 - 0x1a];
    u32 attached : 1;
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

extern void UiObj_AddToRegistry(UiObjectTreeAccess *o);

void UiObj_AttachChild(UiObjectTreeAccess *parentNode, UiObjectTreeAccess *childNode)
{
    if (childNode == 0) {
        return;
    }
    if (childNode->attached != 0) {
        return;
    }
    if (parentNode != 0 && parentNode->count < 4) {
        parentNode->child[parentNode->count] = childNode;
        parentNode->count++;
        parentNode->b4 = 1;
    }
    childNode->parent = parentNode;
    childNode->attached = 1;
    childNode->b3 = 1;
    if (parentNode == 0) {
        UiObj_AddToRegistry(childNode);
    }
}
