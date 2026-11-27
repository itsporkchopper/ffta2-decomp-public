#include "types.h"
extern void *UiElement_FindById(void *p, u32 id);
extern void UiElement_ApplyReferencedImageListAttributesThunk(void *p, s32 a, s32 b);
void UiObj_RefreshPrimaryImageListPolygonIds(u8 *o)
{
    UiElement_ApplyReferencedImageListAttributesThunk(UiElement_FindById(o + 0x24, 0), 0, 0);
}
