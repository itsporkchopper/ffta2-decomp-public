#include "ui_object.h"



void UiObj_RemoveChildEntry(UiObj *parentNode, UiObj *childNode)
{
    s32 childIndex, lastChildIndex;

    if (parentNode == 0) {
        return;
    }
    childIndex = 0;
    goto cond;
body:
    if (childNode != parentNode->children[childIndex]) goto next;
    goto chk;
shift:
    parentNode->children[childIndex] = parentNode->children[childIndex + 1];
    childIndex++;
chk:
    lastChildIndex = parentNode->childCount - 1;
    if (childIndex < lastChildIndex) goto shift;
    parentNode->children[lastChildIndex] = 0;
    parentNode->childCount = parentNode->childCount - 1;
    return;
next:
    childIndex++;
cond:
    if (childIndex < ((volatile UiObj *)parentNode)->childCount) goto body;
}
