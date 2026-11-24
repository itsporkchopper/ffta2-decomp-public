#include "types.h"

typedef struct UiTreeCursorAccess {
    u8 pad0[4];
    struct UiTreeCursorAccess *parent;
    struct UiTreeCursorAccess *child[4];
    u8 count;
    u8 idx;
} UiTreeCursorAccess;

UiTreeCursorAccess *UiObj_StepPostorderCursor(UiTreeCursorAccess *cursor, UiTreeCursorAccess **outVisitedNode)
{
    UiTreeCursorAccess *childNode;

    if (cursor == 0 || outVisitedNode == 0) {
        return 0;
    }
    *outVisitedNode = 0;
top:
    if (cursor->idx >= cursor->count) {
        cursor->idx = 0;
        *outVisitedNode = cursor;
        cursor = cursor->parent;
        if (cursor == 0) {
            *outVisitedNode = 0;
            return cursor;
        }
        cursor->idx++;
        return cursor;
    }
    childNode = cursor->child[cursor->idx];
    if (childNode == 0 || childNode->count == 0) {
        *outVisitedNode = childNode;
        cursor->idx++;
        return cursor;
    }
    cursor = childNode;
    goto top;
}
