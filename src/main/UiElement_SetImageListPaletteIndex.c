#include "types.h"
extern u32 UiElement_ApplyReferencedImageListAttributes(void *element, u32 attributeMode, u32 attributeValue);
u32 UiElement_SetImageListPaletteIndex(void *element, u32 paletteIndex)
{
    return UiElement_ApplyReferencedImageListAttributes(element, 3, paletteIndex);
}
