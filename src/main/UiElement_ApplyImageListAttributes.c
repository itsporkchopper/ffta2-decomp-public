#include "ui_element.h"
#pragma opt_propagation off

extern u8 Graphics_AdvancePolygonId();
extern void UiImage_SetPaletteIndex(UiElement *imageElement, u32 paletteIndex);

u32 UiElement_ApplyImageListAttributes(UiElement **elements, u32 elementCount, u32 attributeMode, u32 attributeValue)
{
    u32 elementIndex;
    UiImageElement *lastImageElement = 0;
    if (elements == 0) return 0xff;
    elementIndex = 0;
    goto cond;
body:
    {
        UiElement *element = elements[elementIndex];
        u32 elementKind = element->kind;
        if (elementKind == 1) {
            elementIndex += ((UiCallbackElement *)element)->associatedRecordSpan;
        } else if (elementKind == 2) {
            lastImageElement = (UiImageElement *)element;
            switch (attributeMode) {
            case 0:
                lastImageElement->polygonId = Graphics_AdvancePolygonId(element);
                break;
            case 1:
                ((UiImageElement *)element)->polygonId = attributeValue;
                attributeValue++;
                break;
            case 2:
                ((UiImageElement *)element)->polygonId = attributeValue;
                break;
            case 3:
                UiImage_SetPaletteIndex(element, attributeValue);
                break;
            }
        }
    }
    elementIndex++;
cond:
    if (elementIndex < elementCount) goto body;
    if (attributeMode != 0 && attributeMode != 1 && attributeMode != 2) goto neg;
    if (lastImageElement != 0) attributeValue = lastImageElement->polygonId;
    else attributeValue = -1;
    goto done;
neg:
    attributeValue = -1;
done:
    return attributeValue;
}
