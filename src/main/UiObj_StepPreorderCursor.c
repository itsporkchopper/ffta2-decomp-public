#include "types.h"

typedef struct UiTreeCursorAccess {
    u8 pad0[4];
    struct UiTreeCursorAccess *parent;
    struct UiTreeCursorAccess *child[4];
    u8 count;
    u8 idx;
} UiTreeCursorAccess;

UiTreeCursorAccess *UiObj_StepPreorderCursor(UiTreeCursorAccess *cursor, UiTreeCursorAccess **outVisitedNode)
{
    UiTreeCursorAccess *childNode;

    if (cursor == 0 || outVisitedNode == 0) {
        return 0;
    }
    *outVisitedNode = 0;
    goto cond;
reset:
    cursor->idx = 0;
    cursor = cursor->parent;
    if (cursor == 0) {
        return 0;
    }
    cursor->idx++;
cond:
    if (cursor->idx >= cursor->count) goto reset;
    childNode = cursor->child[cursor->idx];
    *outVisitedNode = childNode;
    if (childNode != 0 && childNode->count != 0) {
        return childNode;
    }
    cursor->idx++;
    return cursor;
}
