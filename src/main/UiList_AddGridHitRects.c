#include "ui_list.h"

typedef struct UiListGridHitRect {
    s32 left, top, right, bottom;
} UiListGridHitRect;

extern UiElement *UiElement_FindById(void *elementStorage, u32 elementId);
extern s32 UiList_GetVisibleRowCount(UiList *listWidget);
extern s32 UiList_GetVisibleColumnCount(UiList *listWidget);
extern void HitRects_Add(void *hitRects, UiListGridHitRect *bounds, s32 hitFlags);

#pragma opt_lifetimes off
void UiList_AddGridHitRects(UiList *list, void *hitRects, u32 elementId, u8 hitFlags)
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
    UiElement *hitElement;

    gridLeft = list->owner->x + list->object.x;
    gridTop = list->owner->y + list->object.y;
    if (elementId != 0xffff) {
        hitElement = UiElement_FindById(&list->renderObject->elementStorage, elementId);
        gridLeft += hitElement->x;
        gridTop += hitElement->y;
        list->hitElementId = elementId;
        hitWidth = hitElement->widthBits;
        hitHeight = hitElement->heightBits;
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
