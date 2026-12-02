#include "ui_element.h"

void UiElement_SetAssociatedImagesUseUiPolygonIds(UiCallbackElement *element, u32 useUiPolygonIds)
{
    UiElementStorage *storage = element->header.storage;
    s32 scanIndex;
    s32 firstFollowingIndex;
    firstFollowingIndex = element->header.descriptor->elementIndex + 1;
    scanIndex = firstFollowingIndex;
    goto c;
b:
    {
        UiImageElement *imageElement = (UiImageElement *)storage->elements[scanIndex];
        if (imageElement->header.kind == UI_ELEMENT_KIND_IMAGE) {
            if (useUiPolygonIds != 0) {
                imageElement->drawMode |= UI_IMAGE_DRAW_MODE_UI_POLYGON_IDS;
            } else {
                imageElement->drawMode &= ~UI_IMAGE_DRAW_MODE_UI_POLYGON_IDS;
            }
        }
    }
    scanIndex++;
c:
    if (scanIndex < firstFollowingIndex + element->associatedRecordSpan) goto b;
}
