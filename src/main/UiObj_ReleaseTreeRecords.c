#include "types.h"

typedef struct UiObjectTreeAccess {
    u32 f0;
    struct UiObjectTreeAccess *parent;
    struct UiObjectTreeAccess *child[4];
    u8 childCount;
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

extern UiObjectTreeAccess *UiObj_StepPostorderCursor(UiObjectTreeAccess *cursor, void *visitedObjectOut);
extern void UiObj_ReleaseRecord(void *object);
extern void UiObj_RemoveChildEntry(UiObjectTreeAccess *parentNode, UiObjectTreeAccess *childNode);

void UiObj_ReleaseTreeRecords(UiObjectTreeAccess *treeRoot)
{
    UiObjectTreeAccess *cursor;
    UiObjectTreeAccess *parentNode;
    void *visitedObject;

    if (treeRoot->childCount != 0) {
        cursor = treeRoot;
        for (;;) {
            cursor = UiObj_StepPostorderCursor(cursor, &visitedObject);
            if (cursor == 0) break;
            if (visitedObject != 0) {
                UiObj_ReleaseRecord(visitedObject);
            }
        }
    }
    parentNode = treeRoot->parent;
    UiObj_ReleaseRecord(treeRoot);
    if (parentNode == 0) {
        return;
    }
    UiObj_RemoveChildEntry(parentNode, treeRoot);
}
