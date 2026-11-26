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
    u16 f20;
    u8 pad1[0x5e];
    UiListScrollbarPositionAccess *positionBase;
    u8 pad2[0x12];
    s16 cellHeight;
    u8 pad3[0x12];
    s16 faa;
    s16 fac;
    s16 scrollbarXOffset;
    u8 pad4[0x14];
    s32 b0 : 2;
    s32 b2 : 5;
    s32 b7 : 1;
    s32 rest : 24;
} UiListScrollbarGeometryAccess;

typedef struct UiListScrollbarHitRect {
    s32 x0, y0, x1, y1;
} UiListScrollbarHitRect;

extern s32 UiList_GetVisibleRowCount(UiListScrollbarGeometryAccess *w);
extern void HitRects_Add(void *dst, UiListScrollbarHitRect *r, s32 n);

void UiList_AddScrollbarHitRects(UiListScrollbarGeometryAccess *list, void *hitRectList)
{
    UiListScrollbarHitRect rect;
    s32 scrollbarX, scrollbarTop, y2;

    if (!list->b7 || list->faa == 0) {
        return;
    }
    y2 = list->cellHeight * UiList_GetVisibleRowCount(list);
    scrollbarX = list->positionBase->x + list->x - 2;
    scrollbarTop = list->positionBase->y + list->y - 2;
    if (list->b0 == 0) {
        scrollbarX += list->f20 - 7;
    }
    scrollbarX += list->scrollbarXOffset;
    rect.x0 = scrollbarX;
    rect.x1 = scrollbarX + 0xc;
    rect.y0 = scrollbarTop + 0xa;
    y2 = scrollbarTop + y2 - 6;
    rect.y1 = y2;
    HitRects_Add(hitRectList, &rect, 2);
    rect.y0 = scrollbarTop;
    rect.y1 = scrollbarTop + 0xa;
    HitRects_Add(hitRectList, &rect, 2);
    rect.y0 = y2;
    rect.y1 = y2 + 0xa;
    HitRects_Add(hitRectList, &rect, 2);
}
