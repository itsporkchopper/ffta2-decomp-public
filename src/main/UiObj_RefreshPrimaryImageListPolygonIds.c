#include "ui_object.h"
extern void *UiElement_FindById(void *elementStorage, u32 elementId);
extern u32 UiElement_ApplyReferencedImageListAttributesThunk(UiCallbackElement *element, u32 attributeMode, u32 attributeValue);
u32 UiObj_RefreshPrimaryImageListPolygonIds(u8 *object)
{
    return UiElement_ApplyReferencedImageListAttributesThunk(UiElement_FindById(&((UiObj *)object)->elementStorage, 0), 0, 0);
}
