#include "types.h"

typedef struct T {
    u8 pad0[0xc];
    s16 y;
    u8 pad0e[0x20 - 0x0e];
    u8 visible : 1;
    u8 pad21[0x124 - 0x21];
    u16 color;
} T;
typedef struct O {
    u8 pad0[0x10];
    s16 x;
    s16 y;
    u16 windowWidthPixels;
    u8 windowHeightPixels;
    u8 pad17[0x194 - 0x17];
    s16 transitionDelayTicks;
    u8 pad196[0x1a0 - 0x196];
    s32 listWindowState;
    s32 listStatusCode;
    s32 frameScaleFx12;
    u8 pad1ac[4];
    s32 primaryTitleSelector;
    u8 pad1b4[0x270 - 0x1b4];
    u32 pad_b : 1;
    u32 updateEnabled : 1;
    u8 pad274[0x274 - 0x274];
    T *primaryRowTextObjects[128];
    T *secondaryRowTextObjects[128];
    u8 pad674[0x67c - 0x674 - 0];
    s32 listLayoutMode;
    s32 visibilityTransitionMode;
    s32 frameStyleSelector;
    u8 pad688[4];
    u8 choiceCount;
    u8 pad68d;
    u8 selectedChoice;
    u8 pad68f[0x694 - 0x68f];
    s16 targetX;
    u8 pad696[0x79c - 0x696];
    u8 b79c[256];
} O;
typedef struct { u8 pad[0x274]; T *row[256]; } Rows274;
typedef struct { u8 pad[0x474]; T *row[256]; } Rows474;
extern void Obj_SetListWindowTextVisible(O *o, s32 v);
extern void Obj_SetChoiceIndicatorsVisible(O *o, s32 v);
extern void Obj_InitListHitRects(O *o);
extern void TextObject_TranslateArray(void *textObjects, s32 textObjectCount, s32 xDelta, s32 yDelta);
extern void TextObject_TranslateIdArray(void *textObjectIds, s32 textObjectIdCount, s32 xDelta, s32 yDelta);
extern void Obj_SnapListWindowToTargetX(O *listWindow, s32 primaryTextXInset);
extern void Obj_SetUpdateEnabled(O *o, s32 v);
extern void Obj_SetDrawEnabled(O *o, s32 v);
extern void Obj_ProcessListInput(O *o);
extern void TextObject_SetAllGlyphPaletteOffsetsById(s32 a, s32 b);
extern void TextObject_SetVisibleById(s32 a, s32 b);
extern void TextObject_SetAllGlyphPaletteOffsets(T *textObject, s32 paletteOffset);

#pragma opt_lifetimes off
#pragma opt_common_subs off
s32 Obj_UpdateListWindow(O *listWindow)
{
    s32 primaryTextXInset = 0;
    s32 a, bottomClipInset;
    s32 four;
    T *rowTextObject;
    s32 glyphPaletteOffset;
    u32 rowIndex;
    s32 rowTextY;
    u32 rowColor;
    s32 windowOriginY;
    s32 visibilityTransitionMode;
    if (listWindow->updateEnabled == 0) return 0;
    if (listWindow->listLayoutMode == 2) primaryTextXInset = 6;
    switch (listWindow->listWindowState) {
    case 0:
        Obj_SetListWindowTextVisible(listWindow, 0);
        Obj_SetChoiceIndicatorsVisible(listWindow, 0);
        break;
    case 1:
        listWindow->listStatusCode = 1;
        listWindow->transitionDelayTicks -= 1;
        if (listWindow->transitionDelayTicks > 0) break;
        switch (listWindow->visibilityTransitionMode) {
        case 0:
            Obj_SetChoiceIndicatorsVisible(listWindow, 1);
            Obj_InitListHitRects(listWindow);
            break;
        case 1:
            Obj_SetChoiceIndicatorsVisible(listWindow, 1);
            if (listWindow->x <= listWindow->targetX) break;
            listWindow->x -= 16;
            TextObject_TranslateArray((u8 *)listWindow + 0x274, listWindow->choiceCount, -16, 0);
            TextObject_TranslateArray((u8 *)listWindow + 0x474, listWindow->choiceCount, -16, 0);
            TextObject_TranslateIdArray((u8 *)listWindow + 0x674, 1, -16, 0);
            if (listWindow->x > listWindow->targetX) break;
            Obj_SnapListWindowToTargetX(listWindow, primaryTextXInset);
            Obj_InitListHitRects(listWindow);
            break;
        case 2:
            Obj_SetChoiceIndicatorsVisible(listWindow, 1);
            if (listWindow->x >= listWindow->targetX) break;
            listWindow->x += 16;
            TextObject_TranslateArray((u8 *)listWindow + 0x274, listWindow->choiceCount, 16, 0);
            TextObject_TranslateArray((u8 *)listWindow + 0x474, listWindow->choiceCount, 16, 0);
            TextObject_TranslateIdArray((u8 *)listWindow + 0x674, 1, 16, 0);
            if (listWindow->x < listWindow->targetX) break;
            Obj_SnapListWindowToTargetX(listWindow, primaryTextXInset);
            Obj_InitListHitRects(listWindow);
            break;
        case 3:
            Obj_SetListWindowTextVisible(listWindow, 0);
            Obj_SetChoiceIndicatorsVisible(listWindow, 0);
            if (listWindow->frameScaleFx12 >= 0x1000) break;
            listWindow->frameScaleFx12 += 0x300;
            if (listWindow->frameScaleFx12 < 0x1000) break;
            listWindow->frameScaleFx12 = 0x1000;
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
        listWindow->listStatusCode = four;
        listWindow->transitionDelayTicks -= 1;
        if (listWindow->transitionDelayTicks > 0) break;
        switch (listWindow->visibilityTransitionMode) {
        case 0:
            Obj_SetListWindowTextVisible(listWindow, 0);
            Obj_SetChoiceIndicatorsVisible(listWindow, 0);
            Obj_SetUpdateEnabled(listWindow, 0);
            Obj_SetDrawEnabled(listWindow, 0);
            listWindow->listStatusCode = 5;
            break;
        case 1:
            if (listWindow->x >= 0x100) break;
            listWindow->x += 16;
            TextObject_TranslateArray((u8 *)listWindow + 0x274, listWindow->choiceCount, 16, 0);
            TextObject_TranslateArray((u8 *)listWindow + 0x474, listWindow->choiceCount, 16, 0);
            TextObject_TranslateIdArray((u8 *)listWindow + 0x674, 1, 16, 0);
            if (listWindow->x < 0x100) break;
            listWindow->x = 0x100;
            Obj_SetUpdateEnabled(listWindow, 0);
            Obj_SetDrawEnabled(listWindow, 0);
            listWindow->listStatusCode = 5;
            break;
        case 2:
            if (listWindow->x <= -listWindow->windowWidthPixels) break;
            listWindow->x -= 16;
            TextObject_TranslateArray((u8 *)listWindow + 0x274, listWindow->choiceCount, four - 0x14, 0);
            TextObject_TranslateArray((u8 *)listWindow + 0x474, listWindow->choiceCount, -16, 0);
            TextObject_TranslateIdArray((u8 *)listWindow + 0x674, 1, -16, 0);
            a = listWindow->windowWidthPixels;
            if (listWindow->x > -a) break;
            listWindow->x = -a;
            Obj_SetUpdateEnabled(listWindow, 0);
            Obj_SetDrawEnabled(listWindow, 0);
            listWindow->listStatusCode = 5;
            break;
        case 3:
            Obj_SetListWindowTextVisible(listWindow, 0);
            Obj_SetChoiceIndicatorsVisible(listWindow, 0);
            if (listWindow->frameScaleFx12 <= 0xd6) break;
            listWindow->frameScaleFx12 -= 0x300;
            if (listWindow->frameScaleFx12 > 0xd6) break;
            listWindow->frameScaleFx12 = 0;
            Obj_SetUpdateEnabled(listWindow, 0);
            Obj_SetDrawEnabled(listWindow, 0);
            listWindow->listStatusCode = 5;
            break;
        }
        break;
    }
    TextObject_SetAllGlyphPaletteOffsetsById(*(s16 *)((u8 *)listWindow + 0x674), 12);
    rowIndex = 0;
    goto c1;
b1:
    {
        if (listWindow->b79c[rowIndex] & 1) {
            rowColor = 0x4210;
            glyphPaletteOffset = 0;
        } else {
            rowColor = 0x7fff;
            glyphPaletteOffset = (rowIndex == listWindow->selectedChoice) ? 9 : 0;
        }
        ((Rows274 *)listWindow)->row[rowIndex]->color = rowColor;
        TextObject_SetAllGlyphPaletteOffsets(((Rows274 *)listWindow)->row[rowIndex], glyphPaletteOffset);
        if (((Rows474 *)listWindow)->row[rowIndex] != 0) {
            ((Rows474 *)listWindow)->row[rowIndex]->color = rowColor;
            TextObject_SetAllGlyphPaletteOffsets(((Rows474 *)listWindow)->row[rowIndex], glyphPaletteOffset);
        }
    }
    rowIndex++;
c1:
    if (rowIndex < listWindow->choiceCount) goto b1;
    TextObject_SetVisibleById(*(s16 *)((u8 *)listWindow + 0x674), 1);
    visibilityTransitionMode = listWindow->visibilityTransitionMode;
    if (visibilityTransitionMode == 3 && listWindow->listWindowState != 1 && listWindow->listWindowState != 3 && listWindow->listStatusCode != 5) goto go;
    if (visibilityTransitionMode == 3 || listWindow->listWindowState == 3) goto out;
go:
    if (listWindow->primaryTitleSelector != 0) {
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
        rowTextObject = ((Rows274 *)listWindow)->row[rowIndex];
        windowOriginY = listWindow->y;
        rowTextY = rowTextObject->y;
        if (rowTextY >= windowOriginY + a && rowTextY + 0x10 <= windowOriginY + listWindow->windowHeightPixels - bottomClipInset) {
            rowTextObject->visible = 1;
            if (((Rows474 *)listWindow)->row[rowIndex] != 0) ((Rows474 *)listWindow)->row[rowIndex]->visible = 1;
        } else {
            rowTextObject->visible = 0;
            if (((Rows474 *)listWindow)->row[rowIndex] != 0) ((Rows474 *)listWindow)->row[rowIndex]->visible = 0;
        }
    }
    rowIndex++;
c2:
    if (rowIndex < listWindow->choiceCount) goto b2;
out:
    return 0;
}
