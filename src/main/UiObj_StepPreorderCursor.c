#include "ui_object.h"

UiObj *UiObj_StepPreorderCursor(UiObj *cursor, UiObj **outVisitedNode)
{
    UiObj *childNode;

    if (cursor == 0 || outVisitedNode == 0) {
        return 0;
    }
    *outVisitedNode = 0;
    goto cond;
reset:
    cursor->traversalChildIndex = 0;
    cursor = cursor->parent;
    if (cursor == 0) {
        return 0;
    }
    cursor->traversalChildIndex++;
cond:
    if (cursor->traversalChildIndex >= cursor->childCount) goto reset;
    childNode = cursor->children[cursor->traversalChildIndex];
    *outVisitedNode = childNode;
    if (childNode != 0 && childNode->childCount != 0) {
        return childNode;
    }
    cursor->traversalChildIndex++;
    return cursor;
}
