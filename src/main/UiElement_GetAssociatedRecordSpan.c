#include "ui_element.h"

s32 UiElement_GetAssociatedRecordSpan(UiCallbackElement *element)
{
    UiElementDescriptor *descriptor;
    UiElementStorage *storage;
    s32 requiredMatchCount;
    s32 matchedRecords;
    s32 firstFollowingIndex;
    u32 elementId;
    s32 scanIndex;
    descriptor = element->header.descriptor;
    requiredMatchCount = element->associatedMatchCount;
    elementId = descriptor->elementId;
    storage = element->header.storage;
    firstFollowingIndex = descriptor->elementIndex + 1;
    scanIndex = firstFollowingIndex;
    matchedRecords = 0;
    goto c;
b:
    {
        UiElement *followingElement = storage->elements[scanIndex];
        if (elementId == followingElement->descriptor->parentId) {
            matchedRecords++;
            if (followingElement->kind == UI_ELEMENT_KIND_CALLBACK) {
                scanIndex += UiElement_GetAssociatedRecordSpan((UiCallbackElement *)followingElement);
            }
        }
    }
    scanIndex++;
c:
    if (matchedRecords < requiredMatchCount) goto b;
    return scanIndex - firstFollowingIndex;
}
