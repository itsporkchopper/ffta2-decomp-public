#include "obj_window.h"

extern s32 HitRects_InitIndexedStorage(s32 storageIndex);
extern void TextObject_GetArrayPosition(void *textObjects, s32 textObjectCount, s32 textObjectIndex, s32 xOut, s16 *yOut);
extern void HitRects_Add(s32 hitRects, s32 *bounds, s32 hitFlags);
extern void HitRects_Register(s32 hitRects);

#pragma opt_lifetimes off
#pragma opt_loop_invariants off
void Obj_InitListHitRects(ObjListWindow *listWindow)
{
    s32 hitRect[4];
    s16 rowTextY[2];
    s32 i;
    s32 x0;
    listWindow->base.lifecycleState = 4;
    listWindow->base.statusCode = 2;
    listWindow->base.hitRectStorage = HitRects_InitIndexedStorage(0);
    if (listWindow->base.hitRectStorage != 0) {
        s32 rowHitRectWidth = listWindow->base.width;
        x0 = listWindow->base.x;
        if (listWindow->scrollbarEnabled != 0) rowHitRectWidth -= 0x12;
        i = 0;
        goto cond;
    body:
        TextObject_GetArrayPosition(listWindow->primaryRowTextObjects, listWindow->choiceCount, i + (listWindow->selectedChoice - listWindow->selectionRowWithinView), 0, rowTextY);
        hitRect[0] = x0;
        hitRect[2] = x0 + rowHitRectWidth;
        hitRect[1] = rowTextY[0];
        hitRect[3] = rowTextY[0] + 0x10;
        HitRects_Add(listWindow->base.hitRectStorage, hitRect, 1);
        i++;
    cond:
        if (i < listWindow->visibleChoiceRowCount) goto body;
        if (listWindow->scrollbarEnabled != 0) {
            hitRect[0] = listWindow->base.x + listWindow->base.width - 0xd;
            hitRect[1] = listWindow->base.y + listWindow->scrollbarTopInsetPixels + 9;
            hitRect[2] = hitRect[0] + 0xc;
            hitRect[3] = hitRect[1] + listWindow->scrollbarTrackHeight - 0x12;
            HitRects_Add(listWindow->base.hitRectStorage, hitRect, 2);
            hitRect[1] = listWindow->base.y + listWindow->scrollbarTopInsetPixels - 2;
            hitRect[3] = hitRect[1] + 0xb;
            HitRects_Add(listWindow->base.hitRectStorage, hitRect, 2);
            hitRect[1] = listWindow->base.y + listWindow->scrollbarTopInsetPixels + listWindow->scrollbarTrackHeight - 9;
            hitRect[3] = hitRect[1] + 0xb;
            HitRects_Add(listWindow->base.hitRectStorage, hitRect, 2);
        }
        HitRects_Register(listWindow->base.hitRectStorage);
    }
    listWindow->touchConfirmationRow = listWindow->selectionRowWithinView;
    listWindow->touchSelectionRow = listWindow->touchConfirmationRow;
    listWindow->outsideTouchPending = 0;
}
