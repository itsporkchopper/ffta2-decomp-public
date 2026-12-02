#include "obj_window.h"

typedef struct ListRowTextObjectView {
    u8 pad0[0xc];
    s16 y;
    u8 pad0e[0x20 - 0x0e];
    u8 visible : 1;
    u8 pad21[0x124 - 0x21];
    u16 color;
} ListRowTextObjectView;
extern void Obj_SetListWindowTextVisible(ObjListWindow *listWindow, s32 visibilityBitValue);
extern void Obj_SetChoiceIndicatorsVisible(ObjListWindow *listWindow, s32 visible);
extern void Obj_InitListHitRects(ObjListWindow *listWindow);
extern void TextObject_TranslateArray(void *textObjects, s32 textObjectCount, s32 xDelta, s32 yDelta);
extern void TextObject_TranslateIdArray(void *textObjectIds, s32 textObjectIdCount, s32 xDelta, s32 yDelta);
extern void Obj_SnapListWindowToTargetX(ObjListWindow *listWindow, s32 primaryTextXInset);
extern void Obj_SetUpdateEnabled(ObjListWindow *object, s32 updateEnabled);
extern void Obj_SetDrawEnabled(ObjListWindow *object, s32 drawEnabled);
extern void Obj_ProcessListInput(ObjListWindow *window);
extern void TextObject_SetAllGlyphPaletteOffsetsById(s32 textObjectId, s32 paletteOffset);
extern void TextObject_SetVisibleById(s32 textObjectId, s32 visible);
extern void TextObject_SetAllGlyphPaletteOffsets(ListRowTextObjectView *textObject, s32 paletteOffset);

#pragma opt_lifetimes off
#pragma opt_common_subs off
s32 Obj_UpdateListWindow(ObjListWindow *listWindow)
{
    s32 primaryTextXInset = 0;
    s32 a, bottomClipInset;
    s32 four;
    ListRowTextObjectView *rowTextObject;
    s32 glyphPaletteOffset;
    u32 rowIndex;
    s32 rowTextY;
    u32 rowColor;
    s32 windowOriginY;
    s32 visibilityTransitionMode;
    if (listWindow->base.updateEnabled == 0) return 0;
    if (listWindow->listLayoutMode == 2) primaryTextXInset = 6;
    switch (listWindow->base.lifecycleState) {
    case 0:
        Obj_SetListWindowTextVisible(listWindow, 0);
        Obj_SetChoiceIndicatorsVisible(listWindow, 0);
        break;
    case 1:
        listWindow->base.statusCode = 1;
        listWindow->base.transitionDelayTicks -= 1;
        if (listWindow->base.transitionDelayTicks > 0) break;
        switch (listWindow->visibilityTransitionMode) {
        case 0:
            Obj_SetChoiceIndicatorsVisible(listWindow, 1);
            Obj_InitListHitRects(listWindow);
            break;
        case 1:
            Obj_SetChoiceIndicatorsVisible(listWindow, 1);
            if (listWindow->base.x <= listWindow->targetX) break;
            listWindow->base.x -= 16;
            TextObject_TranslateArray(listWindow->primaryRowTextObjects, listWindow->choiceCount, -16, 0);
            TextObject_TranslateArray(listWindow->secondaryRowTextObjects, listWindow->choiceCount, -16, 0);
            TextObject_TranslateIdArray(&listWindow->extraTextObjectId, 1, -16, 0);
            if (listWindow->base.x > listWindow->targetX) break;
            Obj_SnapListWindowToTargetX(listWindow, primaryTextXInset);
            Obj_InitListHitRects(listWindow);
            break;
        case 2:
            Obj_SetChoiceIndicatorsVisible(listWindow, 1);
            if (listWindow->base.x >= listWindow->targetX) break;
            listWindow->base.x += 16;
            TextObject_TranslateArray(listWindow->primaryRowTextObjects, listWindow->choiceCount, 16, 0);
            TextObject_TranslateArray(listWindow->secondaryRowTextObjects, listWindow->choiceCount, 16, 0);
            TextObject_TranslateIdArray(&listWindow->extraTextObjectId, 1, 16, 0);
            if (listWindow->base.x < listWindow->targetX) break;
            Obj_SnapListWindowToTargetX(listWindow, primaryTextXInset);
            Obj_InitListHitRects(listWindow);
            break;
        case 3:
            Obj_SetListWindowTextVisible(listWindow, 0);
            Obj_SetChoiceIndicatorsVisible(listWindow, 0);
            if (listWindow->base.frameScaleFx12 >= 0x1000) break;
            listWindow->base.frameScaleFx12 += 0x300;
            if (listWindow->base.frameScaleFx12 < 0x1000) break;
            listWindow->base.frameScaleFx12 = 0x1000;
            Obj_SetChoiceIndicatorsVisible(listWindow, 1);
            Obj_InitListHitRects(listWindow);
            break;
        }
        break;
    case 4:
        Obj_ProcessListInput(listWindow);
        break;
    case 3:
        four = 4;
        listWindow->base.statusCode = four;
        listWindow->base.transitionDelayTicks -= 1;
        if (listWindow->base.transitionDelayTicks > 0) break;
        switch (listWindow->visibilityTransitionMode) {
        case 0:
            Obj_SetListWindowTextVisible(listWindow, 0);
            Obj_SetChoiceIndicatorsVisible(listWindow, 0);
            Obj_SetUpdateEnabled(listWindow, 0);
            Obj_SetDrawEnabled(listWindow, 0);
            listWindow->base.statusCode = 5;
            break;
        case 1:
            if (listWindow->base.x >= 0x100) break;
            listWindow->base.x += 16;
            TextObject_TranslateArray(listWindow->primaryRowTextObjects, listWindow->choiceCount, 16, 0);
            TextObject_TranslateArray(listWindow->secondaryRowTextObjects, listWindow->choiceCount, 16, 0);
            TextObject_TranslateIdArray(&listWindow->extraTextObjectId, 1, 16, 0);
            if (listWindow->base.x < 0x100) break;
            listWindow->base.x = 0x100;
            Obj_SetUpdateEnabled(listWindow, 0);
            Obj_SetDrawEnabled(listWindow, 0);
            listWindow->base.statusCode = 5;
            break;
        case 2:
            if (listWindow->base.x <= -listWindow->base.width) break;
            listWindow->base.x -= 16;
            TextObject_TranslateArray(listWindow->primaryRowTextObjects, listWindow->choiceCount, four - 0x14, 0);
            TextObject_TranslateArray(listWindow->secondaryRowTextObjects, listWindow->choiceCount, -16, 0);
            TextObject_TranslateIdArray(&listWindow->extraTextObjectId, 1, -16, 0);
            a = listWindow->base.width;
            if (listWindow->base.x > -a) break;
            listWindow->base.x = -a;
            Obj_SetUpdateEnabled(listWindow, 0);
            Obj_SetDrawEnabled(listWindow, 0);
            listWindow->base.statusCode = 5;
            break;
        case 3:
            Obj_SetListWindowTextVisible(listWindow, 0);
            Obj_SetChoiceIndicatorsVisible(listWindow, 0);
            if (listWindow->base.frameScaleFx12 <= 0xd6) break;
            listWindow->base.frameScaleFx12 -= 0x300;
            if (listWindow->base.frameScaleFx12 > 0xd6) break;
            listWindow->base.frameScaleFx12 = 0;
            Obj_SetUpdateEnabled(listWindow, 0);
            Obj_SetDrawEnabled(listWindow, 0);
            listWindow->base.statusCode = 5;
            break;
        }
        break;
    }
    TextObject_SetAllGlyphPaletteOffsetsById(*(s16 *)(&listWindow->extraTextObjectId), 12);
    rowIndex = 0;
    goto c1;
b1:
    {
        if (listWindow->rowFlags[rowIndex] & 1) {
            rowColor = 0x4210;
            glyphPaletteOffset = 0;
        } else {
            rowColor = 0x7fff;
            glyphPaletteOffset = (rowIndex == listWindow->selectedChoice) ? 9 : 0;
        }
        ((ListRowTextObjectView *)listWindow->primaryRowTextObjects[rowIndex])->color = rowColor;
        TextObject_SetAllGlyphPaletteOffsets(((ListRowTextObjectView *)listWindow->primaryRowTextObjects[rowIndex]), glyphPaletteOffset);
        if (((ListRowTextObjectView *)listWindow->secondaryRowTextObjects[rowIndex]) != 0) {
            ((ListRowTextObjectView *)listWindow->secondaryRowTextObjects[rowIndex])->color = rowColor;
            TextObject_SetAllGlyphPaletteOffsets(((ListRowTextObjectView *)listWindow->secondaryRowTextObjects[rowIndex]), glyphPaletteOffset);
        }
    }
    rowIndex++;
c1:
    if (rowIndex < listWindow->choiceCount) goto b1;
    TextObject_SetVisibleById(*(s16 *)(&listWindow->extraTextObjectId), 1);
    visibilityTransitionMode = listWindow->visibilityTransitionMode;
    if (visibilityTransitionMode == 3 && listWindow->base.lifecycleState != 1 && listWindow->base.lifecycleState != 3 && listWindow->base.statusCode != 5) goto go;
    if (visibilityTransitionMode == 3 || listWindow->base.lifecycleState == 3) goto out;
go:
    if (listWindow->base.titles[0].titleSelector != 0) {
        if (listWindow->frameStyleSelector == 0) { a = 0xe; bottomClipInset = 6; } else { a = 0xd; bottomClipInset = 4; }
    } else if (listWindow->listLayoutMode == 2) {
        a = 0x11; bottomClipInset = 6;
    } else if (listWindow->frameStyleSelector == 0) {
        a = 2; bottomClipInset = 6;
    } else {
        a = 4; bottomClipInset = a;
    }
    rowIndex = 0;
    goto c2;
b2:
    {
        rowTextObject = ((ListRowTextObjectView *)listWindow->primaryRowTextObjects[rowIndex]);
        windowOriginY = listWindow->base.y;
        rowTextY = rowTextObject->y;
        if (rowTextY >= windowOriginY + a && rowTextY + 0x10 <= windowOriginY + listWindow->base.height - bottomClipInset) {
            rowTextObject->visible = 1;
            if (((ListRowTextObjectView *)listWindow->secondaryRowTextObjects[rowIndex]) != 0) ((ListRowTextObjectView *)listWindow->secondaryRowTextObjects[rowIndex])->visible = 1;
        } else {
            rowTextObject->visible = 0;
            if (((ListRowTextObjectView *)listWindow->secondaryRowTextObjects[rowIndex]) != 0) ((ListRowTextObjectView *)listWindow->secondaryRowTextObjects[rowIndex])->visible = 0;
        }
    }
    rowIndex++;
c2:
    if (rowIndex < listWindow->choiceCount) goto b2;
out:
    return 0;
}
