#include "name_entry.h"

typedef struct { u16 elementIds[8]; } NameEntryLayoutElementIdRow;
typedef struct { s32 x0, y0, x1, y1; } HitRect;

extern NameEntryLayoutElementIdRow gNameEntryFirstLayoutSelectorVisualElementIds[];
extern UiElement *UiElement_FindById(void *, u32);
extern void HitRects_Add(void *, HitRect *, u32);

#pragma opt_strength_reduction off
void NameEntry_AddLayoutSelectorHitRects(NameEntryLayoutSelectorWindow *layoutSelectorWindow)
{
    HitRect hitRect;
    NameEntryWindow *parentWindow = layoutSelectorWindow->parentWindow;
    s32 i = 0;
    goto cond;
body:
    {
        UiElement *element = UiElement_FindById(&layoutSelectorWindow->header.object.elementStorage, gNameEntryFirstLayoutSelectorVisualElementIds[i].elementIds[0]);
        hitRect.x0 = layoutSelectorWindow->header.object.x + element->x;
        hitRect.y0 = layoutSelectorWindow->header.object.y + element->y;
        hitRect.x1 = hitRect.x0 + element->widthBits;
        hitRect.y1 = hitRect.y0 + element->heightBits;
        HitRects_Add(parentWindow->hitRects, &hitRect, 4);
        i++;
    }
cond:
    if (i < NAME_ENTRY_LAYOUT_COUNT) goto body;
}
#pragma opt_strength_reduction reset
