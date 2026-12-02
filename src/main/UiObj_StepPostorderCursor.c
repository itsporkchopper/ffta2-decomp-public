#include "ui_object.h"

UiObj *UiObj_StepPostorderCursor(UiObj *cursor, UiObj **outVisitedNode)
{
    UiObj *childNode;

    if (cursor == 0 || outVisitedNode == 0) {
        return 0;
    }
    *outVisitedNode = 0;
top:
    if (cursor->traversalChildIndex >= cursor->childCount) {
        cursor->traversalChildIndex = 0;
        *outVisitedNode = cursor;
        cursor = cursor->parent;
        if (cursor == 0) {
            *outVisitedNode = 0;
            return cursor;
        }
        cursor->traversalChildIndex++;
        return cursor;
    }
    childNode = cursor->children[cursor->traversalChildIndex];
    if (childNode == 0 || childNode->childCount == 0) {
        *outVisitedNode = childNode;
        cursor->traversalChildIndex++;
        return cursor;
    }
    cursor = childNode;
    goto top;
}
