#include "types.h"

typedef struct UiListScrollbarPositionAccess {
    u8 pad[0x1c];
    s16 x;
    s16 y;
} UiListScrollbarPositionAccess;

typedef struct UiListScrollbarGeometryAccess {
    u8 pad0[0x1c];
    s16 x;
    s16 y;
    u16 width;
    u8 pad1[0x5e];
    UiListScrollbarPositionAccess *positionBase;
    u8 pad2[0x12];
    s16 cellHeight;
    u8 pad3[0x12];
    s16 hasScrollableRows;
    s16 fac;
    s16 scrollbarXOffset;
    u8 pad4[0x14];
    s32 scrollbarSideMode : 2;
    s32 b2 : 5;
    s32 scrollbarEnabled : 1;
    s32 rest : 24;
} UiListScrollbarGeometryAccess;

typedef struct UiListScrollbarHitRect {
    s32 left, top, right, bottom;
} UiListScrollbarHitRect;

extern s32 UiList_GetVisibleRowCount(UiListScrollbarGeometryAccess *listWidget);
extern void HitRects_Add(void *hitRects, UiListScrollbarHitRect *bounds, s32 hitFlags);

void UiList_AddScrollbarHitRects(UiListScrollbarGeometryAccess *list, void *hitRectList)
{
    UiListScrollbarHitRect rect;
    s32 scrollbarX, scrollbarTop, y2;

    if (!list->scrollbarEnabled || list->hasScrollableRows == 0) {
        return;
    }
    y2 = list->cellHeight * UiList_GetVisibleRowCount(list);
    scrollbarX = list->positionBase->x + list->x - 2;
    scrollbarTop = list->positionBase->y + list->y - 2;
    if (list->scrollbarSideMode == 0) {
        scrollbarX += list->width - 7;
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
