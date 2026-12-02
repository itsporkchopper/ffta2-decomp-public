#include "ui_list.h"

extern void HitRects_Init(void *hitRects);
extern void UiList_AddGridHitRects(UiList *list, void *hitRects, s32 elementId, s32 hitFlags);
extern void UiList_AddScrollbarHitRects(UiList *list, void *hitRectList);

void UiList_InitHitRects(UiList *list, u8 *hitRects, s32 elementId, u32 skipHitRectPopulation)
{
    HitRects_Init(hitRects);
    list->hitRects = hitRects;
    list->skipHitRectPopulation = skipHitRectPopulation;
    if (skipHitRectPopulation != 0) {
        return;
    }
    UiList_AddGridHitRects(list, hitRects, elementId, 1);
    UiList_AddScrollbarHitRects(list, hitRects);
}
