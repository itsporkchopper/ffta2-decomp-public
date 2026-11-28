#include "types.h"
#pragma opt_propagation off

typedef struct UiImageAttributeListElementPrefixView {
    u8 pad0[8];
    u32 pad : 19;
    u32 kind : 3;
    u32 rest : 10;
    u8 pad0c[0x1b - 0xc];
    u8 polygonId;
    u8 paletteIndex;
    u8 f1d;
    u16 associatedRecordSpan;
} UiImageAttributeListElementPrefixView;

extern u8 Graphics_AdvancePolygonId();
extern void UiImage_SetPaletteIndex(UiImageAttributeListElementPrefixView *imageElement, u32 paletteIndex);

u32 UiElement_ApplyImageListAttributes(UiImageAttributeListElementPrefixView **elements, u32 elementCount, u32 attributeMode, u32 v)
{
    u32 elementIndex;
    UiImageAttributeListElementPrefixView *lastImageElement = 0;
    if (elements == 0) return 0xff;
    elementIndex = 0;
    goto cond;
body:
    {
        UiImageAttributeListElementPrefixView *element = elements[elementIndex];
        u32 elementKind = element->kind;
        if (elementKind == 1) {
            elementIndex += element->associatedRecordSpan;
        } else if (elementKind == 2) {
            lastImageElement = element;
            switch (attributeMode) {
            case 0:
                lastImageElement->polygonId = Graphics_AdvancePolygonId(element);
                break;
            case 1:
                element->polygonId = v;
                v++;
                break;
            case 2:
                element->polygonId = v;
                break;
            case 3:
                UiImage_SetPaletteIndex(element, v);
                break;
            }
        }
    }
    elementIndex++;
cond:
    if (elementIndex < elementCount) goto body;
    if (attributeMode != 0 && attributeMode != 1 && attributeMode != 2) goto neg;
    if (lastImageElement != 0) v = lastImageElement->polygonId;
    else v = -1;
    goto done;
neg:
    v = -1;
done:
    return v;
}
