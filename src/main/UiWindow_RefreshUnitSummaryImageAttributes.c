#include "ui_object.h"

extern const u16 gUiWindowUnitSummaryImageElementIdsStorage[];
extern UiElement *UiElement_FindById(UiElementStorage *elementStorage, u32 elementId);
extern s32 Graphics_AdvancePolygonId(void);
extern u32 UiElement_ApplyReferencedImageListAttributesThunk(UiCallbackElement *element, u32 attributeMode, u32 attributeValue);

void UiWindow_RefreshUnitSummaryImageAttributes(u8 *self)
{
    u32 i = 0;
    UiCallbackElement *element;

    goto cond;
body:
    element = (UiCallbackElement *)UiElement_FindById(&((UiObj *)self)->elementStorage, gUiWindowUnitSummaryImageElementIdsStorage[i]);
    UiElement_ApplyReferencedImageListAttributesThunk(element, 2, Graphics_AdvancePolygonId());
    i++;
cond:
    if (i < 5) goto body;
}
