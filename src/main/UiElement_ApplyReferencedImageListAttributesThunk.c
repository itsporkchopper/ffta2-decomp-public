#include "ui_element.h"
extern u32 UiElement_ApplyReferencedImageListAttributes(UiCallbackElement *element, u32 attributeMode, u32 attributeValue);
u32 UiElement_ApplyReferencedImageListAttributesThunk(UiCallbackElement *element, u32 attributeMode, u32 attributeValue)
{
    return UiElement_ApplyReferencedImageListAttributes(element, attributeMode, attributeValue);
}
