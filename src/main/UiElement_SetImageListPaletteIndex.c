#include "types.h"
extern u32 UiElement_ApplyReferencedImageListAttributes(void *o, u32 m, u32 v);
u32 UiElement_SetImageListPaletteIndex(void *o, u32 v)
{
    return UiElement_ApplyReferencedImageListAttributes(o, 3, v);
}
