#include "types.h"

typedef struct UiListHitParentPositionView {
    u8 pad[0x1c];
    s16 xPosition;
    s16 yPosition;
} UiListHitParentPositionView;

typedef struct UiListHitElementGeometryPrefixView {
    u8 pad[0xc];
    s16 xPosition;
    s16 yPosition;
    u16 width;
    u16 height;
} UiListHitElementGeometryPrefixView;

typedef struct UiListGridHitGeometryPrefixView {
    u8 pad0[0x1c];
    s16 xPosition;
    s16 yPosition;
    u8 pad1[0x5c];
    u8 *contentObject;
    UiListHitParentPositionView *parentObject;
    u8 pad2[0x10];
    s16 cellWidth;
    s16 cellHeight;
    u8 pad3[0x08];
    s16 itemCount;
    u8 pad4[0x08];
    s16 hasScrollableRows;
    u8 pad5[0x10];
    s16 hitElementId;
    u8 pad7[4];
    s32 b0 : 2;
    s32 b2 : 5;
    s32 scrollbarEnabled : 1;
    s32 rest : 24;
} UiListGridHitGeometryPrefixView;

typedef struct UiListGridHitRect {
    s32 left, top, right, bottom;
} UiListGridHitRect;

extern UiListHitElementGeometryPrefixView *UiElement_FindById(void *elementStorage, u32 elementId);
extern s32 UiList_GetVisibleRowCount(UiListGridHitGeometryPrefixView *listWidget);
extern s32 UiList_GetVisibleColumnCount(UiListGridHitGeometryPrefixView *listWidget);
extern void HitRects_Add(void *hitRects, UiListGridHitRect *bounds, s32 hitFlags);

#pragma opt_lifetimes off
void UiList_AddGridHitRects(UiListGridHitGeometryPrefixView *list, void *hitRects, u32 elementId, u8 hitFlags)
{
    s32 cellBottom;
    s32 visibleCellIndex;
    s32 cellTop;
    s32 columnIndex;
    s32 gridLeft;
    s32 hitWidth;
    s32 rowIndex;
    s32 gridTop;
    s32 hitHeight;
    UiListGridHitRect hitRect;
    UiListHitElementGeometryPrefixView *hitElement;

    gridLeft = list->parentObject->xPosition + list->xPosition;
    gridTop = list->parentObject->yPosition + list->yPosition;
    if (elementId != 0xffff) {
        hitElement = UiElement_FindById(list->contentObject + 0x24, elementId);
        gridLeft += hitElement->xPosition;
        gridTop += hitElement->yPosition;
        list->hitElementId = elementId;
        hitWidth = hitElement->width;
        hitHeight = hitElement->height;
    } else {
        hitWidth = list->cellWidth;
        if (list->scrollbarEnabled && list->hasScrollableRows != 0) {
            hitWidth -= 8;
        }
        hitHeight = list->cellHeight;
    }
    visibleCellIndex = 0;
    rowIndex = 0;
    goto ocond;
obody:
    cellTop = list->cellHeight * rowIndex + gridTop;
    cellBottom = cellTop + hitHeight;
    columnIndex = 0;
    goto icond;
ibody:
    if (visibleCellIndex >= list->itemCount) {
        return;
    }
    hitRect.left = list->cellWidth * columnIndex + gridLeft;
    hitRect.top = cellTop;
    hitRect.bottom = cellBottom;
    hitRect.right = hitRect.left + hitWidth;
    HitRects_Add(hitRects, &hitRect, hitFlags);
    columnIndex++;
    visibleCellIndex++;
icond:
    if (columnIndex < UiList_GetVisibleColumnCount(list)) goto ibody;
    rowIndex++;
ocond:
    if (rowIndex < UiList_GetVisibleRowCount(list)) goto obody;
}
