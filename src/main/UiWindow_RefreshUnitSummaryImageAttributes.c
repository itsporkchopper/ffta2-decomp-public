#include "types.h"

extern const u16 gUiWindowUnitSummaryImageElementIdsStorage[];
extern s32 UiElement_FindById(void *p, s32 n);
extern s32 Graphics_AdvancePolygonId(void);
extern void UiElement_ApplyReferencedImageListAttributesThunk(s32 a, s32 b, s32 c);

void UiWindow_RefreshUnitSummaryImageAttributes(u8 *self)
{
    u32 i = 0;
    s32 h;

    goto cond;
body:
    h = UiElement_FindById(self + 0x24, gUiWindowUnitSummaryImageElementIdsStorage[i]);
    UiElement_ApplyReferencedImageListAttributesThunk(h, 2, Graphics_AdvancePolygonId());
    i++;
cond:
    if (i < 5) goto body;
}
