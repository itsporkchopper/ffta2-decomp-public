#include "ui_list.h"

typedef struct UiListScrollbarHitRect {
    s32 left, top, right, bottom;
} UiListScrollbarHitRect;

extern s32 UiList_GetVisibleRowCount(UiList *listWidget);
extern void HitRects_Add(void *hitRects, UiListScrollbarHitRect *bounds, s32 hitFlags);

void UiList_AddScrollbarHitRects(UiList *list, void *hitRectList)
{
    UiListScrollbarHitRect rect;
    s32 scrollbarX, scrollbarTop, y2;

    if (!list->scrollbarEnabled || list->hasScrollableRows == 0) {
        return;
    }
    y2 = list->cellHeight * UiList_GetVisibleRowCount(list);
    scrollbarX = list->owner->x + list->object.x - 2;
    scrollbarTop = list->owner->y + list->object.y - 2;
    if (list->scrollbarSideMode == 0) {
        scrollbarX += list->object.widthBits - 7;
    }
    scrollbarX += list->scrollbarXOffset;
    rect.left = scrollbarX;
    rect.right = scrollbarX + 0xc;
    rect.top = scrollbarTop + 0xa;
    y2 = scrollbarTop + y2 - 6;
    rect.bottom = y2;
    HitRects_Add(hitRectList, &rect, 2);
    rect.top = scrollbarTop;
    rect.bottom = scrollbarTop + 0xa;
    HitRects_Add(hitRectList, &rect, 2);
    rect.top = y2;
    rect.bottom = y2 + 0xa;
    HitRects_Add(hitRectList, &rect, 2);
}
