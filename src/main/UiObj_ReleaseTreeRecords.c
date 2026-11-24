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

extern UiObjectTreeAccess *UiObj_StepPostorderCursor(UiObjectTreeAccess *n, void *out);
extern void UiObj_ReleaseRecord(void *o);
extern void UiObj_RemoveChildEntry(UiObjectTreeAccess *n, UiObjectTreeAccess *c);

void UiObj_ReleaseTreeRecords(UiObjectTreeAccess *self)
{
    UiObjectTreeAccess *cursor;
    UiObjectTreeAccess *parentNode;
    void *visitedNode;

    if (self->count != 0) {
        cursor = self;
        for (;;) {
            cursor = UiObj_StepPostorderCursor(cursor, &visitedNode);
            if (cursor == 0) break;
            if (visitedNode != 0) {
                UiObj_ReleaseRecord(visitedNode);
            }
        }
    }
    parentNode = self->parent;
    UiObj_ReleaseRecord(self);
    if (parentNode == 0) {
        return;
    }
    UiObj_RemoveChildEntry(parentNode, self);
}
