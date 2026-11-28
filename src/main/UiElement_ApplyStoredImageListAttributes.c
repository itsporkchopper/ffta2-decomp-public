#include "types.h"
typedef struct {
    u8 pad[0x28];
    void *elements;
    u32 elementCount;
} UiStoredElementAttributeListPrefixView;
extern u32 UiElement_ApplyImageListAttributes(void *elements, u32 elementCount, u32 attributeMode, u32 attributeValue);
u32 UiElement_ApplyStoredImageListAttributes(UiStoredElementAttributeListPrefixView *object, u32 attributeMode, u32 attributeValue)
{
    if (object == 0) {
        return 0xff;
    }
    return UiElement_ApplyImageListAttributes(object->elements, object->elementCount, attributeMode, attributeValue);
}
