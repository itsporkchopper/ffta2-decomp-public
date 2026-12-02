#include "obj_window.h"
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#pragma opt_propagation off
#pragma opt_strength_reduction off

extern void MI_CpuFill8(void *destination, s32 fillByte, s32 byteCount);
extern s32 Text_GetLineWidth(s32 text, s32 unused);
extern s32 Text_GetFormattedValueWidth(s32 value);
extern void *Heap_AllocById(s32 heapId, s32 byteCount);
extern s32 _s32_div_f(s32 numerator, s32 denominator);
extern void *TextObject_CreateFromParametersThunk(void *parameters);
extern s32 TextObject_CountActiveGlyphSlots(void *textObject);
extern void Obj_RefreshListGlyphUploads(void *listWindow);

typedef struct {
    u8 f0 : 1;
    u8 f1 : 1;
    u8 f2 : 1;
    u8 f3 : 1;
} Fl;

typedef struct {
    s16 x;
    s16 y;
    s32 positionZ;
    s32 revealDelay;
    s32 textOrFormattedValue;
    s32 f10;
    u8 pad[0x148 - 0x14];
    s32 f148;
    void *visibilityOwner;
    u8 alpha;
    u8 pad1;
    u16 vertexColor;
    u8 pad2[4];
    s32 allocationHeapId;
    Fl f15c;
} ListRowTextParametersView;

typedef struct {
    u8 f0;
    s32 p[0x80];
    u8 pad[0x204 - 0x204];
} C0;

typedef struct {
    u8 rowCount;
    u8 pad0[3];
    s32 primaryTextInputs[0x80];
    s32 secondaryTextOrValues[0x80];
    s32 f404;
    u16 rowItemIds[0x40];
    u8 pad1[0x508 - 0x488];
    s32 textAllocationHeapId;
    Fl f50c;
} ListTextRowsInputView;


typedef struct {
    u8 columnGapPixels;
    u8 rightPaddingPixels;
    s16 secondaryGlyphCountFloor;
} ListTextColumnLayoutArguments;

typedef struct {
    s32 secondaryTextAlignmentMode;
    ListTextColumnLayoutArguments packedColumnLayoutArguments;
} ListTextRowLayoutArgumentWords;

void Obj_BuildListTextRows(ObjListWindow *listWindow, ListTextRowsInputView *rowInputs, ListTextRowLayoutArgumentWords rowLayoutArguments)
{
    ListRowTextParametersView textParameters;
    s32 maxPrimaryGlyphCount;
    s32 maxSecondaryGlyphCount;
    u8 columnGapPixels;
    s32 i;
    s32 secondaryGlyphCountFloor;
    s32 z;
    u32 maxPrimaryTextWidth;
    s32 extraTextInsetX;
    s32 activeGlyphCount;
    u32 pb;
    u32 hasScrollableRows;

    maxPrimaryGlyphCount = -1;
    secondaryGlyphCountFloor = rowLayoutArguments.packedColumnLayoutArguments.secondaryGlyphCountFloor;
    maxSecondaryGlyphCount = -1;
    maxPrimaryTextWidth = 0;
    pb = rowLayoutArguments.packedColumnLayoutArguments.rightPaddingPixels;
    columnGapPixels = rowLayoutArguments.packedColumnLayoutArguments.columnGapPixels;
    extraTextInsetX = 0;
    if (secondaryGlyphCountFloor != 0) maxSecondaryGlyphCount = secondaryGlyphCountFloor;
    listWindow->scrollPixelsRemaining = maxPrimaryTextWidth;
    listWindow->base.unk_198 = rowInputs->f404;
    listWindow->choiceCount = rowInputs->rowCount;
    extraTextInsetX = listWindow->listLayoutMode == 2 ? 6 : extraTextInsetX;
    i = 0;
    z = i;

    goto c1;
b1:
    {
        u32 primaryTextWidth = Text_GetLineWidth(rowInputs->primaryTextInputs[i], z);
        if (maxPrimaryTextWidth < primaryTextWidth) maxPrimaryTextWidth = primaryTextWidth;
    }
    i++;
c1:
    if (i < listWindow->choiceCount) goto b1;
    i = 0;
    goto c2;
b2:
    {
        z = listWindow->selectedChoice - listWindow->selectionRowWithinView;
        MI_CpuFill8(&textParameters, 0, 0x160);
        textParameters.alpha = 0x1f;
        textParameters.vertexColor = 0x7fff;
        textParameters.f15c.f0 = 1;
        textParameters.f15c.f3 = rowInputs->f50c.f1;
        textParameters.allocationHeapId = rowInputs->textAllocationHeapId;
        if (i >= listWindow->selectedChoice - listWindow->selectionRowWithinView && i <= (listWindow->selectedChoice - listWindow->selectionRowWithinView) + listWindow->visibleChoiceRowCount) {
            textParameters.f15c.f0 = 1;
        } else {
            textParameters.f15c.f0 = 0;
        }
        textParameters.revealDelay = 0;
        textParameters.textOrFormattedValue = rowInputs->primaryTextInputs[i];
        textParameters.f148 = listWindow->base.unk_198;
        textParameters.visibilityOwner = listWindow;
        textParameters.x = listWindow->base.x + 0x10 + extraTextInsetX;
        if (listWindow->listLayoutMode == 0) {
            s32 untitledTopInsetPixels;
            s32 titledTopInsetPixels;
            if (listWindow->frameStyleSelector == 0) {
                untitledTopInsetPixels = 2;
                titledTopInsetPixels = 0xe;
            } else {
                untitledTopInsetPixels = 4;
                titledTopInsetPixels = 0xd;
            }
            if (listWindow->base.titles[0].titleSelector == 0) {
                textParameters.y = listWindow->base.y + untitledTopInsetPixels + i * 16 - z * 16;
            } else if (listWindow->base.titles[1].titleSelector == 0 || i < listWindow->base.titles[1].rowIndex) {
                textParameters.y = listWindow->base.y + titledTopInsetPixels + i * 16 - z * 16;
            } else {
                textParameters.y = listWindow->base.y + titledTopInsetPixels * 2 + i * 16 - z * 16;
            }
        } else if (listWindow->listLayoutMode == 1) {
            if (i == 0) textParameters.y = listWindow->base.y + 0xe - z * 16;
            else textParameters.y = listWindow->base.y + 0x12 + i * 16 - z * 16;
        } else if (listWindow->listLayoutMode == 2) {
            textParameters.y = listWindow->base.y + 0x11 + i * 16 - z * 16;
        }
        textParameters.positionZ = -300;
        listWindow->primaryRowTextObjects[i] = TextObject_CreateFromParametersThunk(&textParameters);
        activeGlyphCount = TextObject_CountActiveGlyphSlots(listWindow->primaryRowTextObjects[i]);
        if (maxPrimaryGlyphCount < activeGlyphCount) maxPrimaryGlyphCount = activeGlyphCount;
        if (rowInputs->secondaryTextOrValues[i] != 0) {
            textParameters.textOrFormattedValue = rowInputs->secondaryTextOrValues[i];
            textParameters.f15c.f2 = rowInputs->f50c.f0;
            textParameters.f15c.f0 = 1;
            switch (*(s32 *)&rowLayoutArguments.secondaryTextAlignmentMode) {
            case 1:
                textParameters.x = listWindow->base.x + 0x10 + extraTextInsetX + maxPrimaryTextWidth + columnGapPixels;
                break;
            case 2: {
                s32 secondaryTextWidth;
                if (textParameters.f15c.f2 == 1) secondaryTextWidth = Text_GetFormattedValueWidth(rowInputs->secondaryTextOrValues[i]);
                else secondaryTextWidth = Text_GetLineWidth(rowInputs->secondaryTextOrValues[i], 0);
                if (listWindow->visibleChoiceRowCount < rowInputs->rowCount) textParameters.x = listWindow->base.x + listWindow->base.width - 0x12 - pb - secondaryTextWidth;
                else textParameters.x = listWindow->base.x + listWindow->base.width - 8 - pb - secondaryTextWidth;
                break;
            }
            }
            listWindow->secondaryRowTextObjects[i] = TextObject_CreateFromParametersThunk(&textParameters);
            listWindow->rowFlags[i] |= 2;
            activeGlyphCount = TextObject_CountActiveGlyphSlots(listWindow->secondaryRowTextObjects[i]);
            if (maxSecondaryGlyphCount < activeGlyphCount) maxSecondaryGlyphCount = activeGlyphCount;
        }
        *(u16 *)((u8 *)listWindow + 0x69c + i * 2) = rowInputs->rowItemIds[i];
    }
    i++;
c2:
    if (i < listWindow->choiceCount) goto b2;
    {
        if (maxPrimaryGlyphCount <= 0) maxPrimaryGlyphCount = 1;
        z = listWindow->visibleChoiceRowCount + 2;
        hasScrollableRows = listWindow->choiceCount > listWindow->visibleChoiceRowCount;
        pb = maxPrimaryGlyphCount << 6;
        i = 0;
        goto l1c;
l1b:
        if (hasScrollableRows || (i != 0 && i != z - 1)) {
            listWindow->rowGlyphDestinations[i] = (s32)Heap_AllocById(1, pb);
        }
        i++;
l1c:
        if (i < z) goto l1b;
        if (maxSecondaryGlyphCount > 0) {
            i = 0;
            goto l2c;
l2b:
            if (hasScrollableRows || (i != 0 && i != z - 1)) {
                listWindow->rowGlyphDestinations[i + z] = (s32)Heap_AllocById(1, (maxSecondaryGlyphCount + 1) << 6);
            }
            i++;
l2c:
            if (i < z) goto l2b;
        }
        Obj_RefreshListGlyphUploads(listWindow);
        if (hasScrollableRows == 0) {
            listWindow->scrollbarEnabled = 0;
            return;
        }
        listWindow->scrollbarEnabled = 1;
        listWindow->unk_69a = _s32_div_f(listWindow->visibleChoiceRowCount * listWindow->scrollbarTrackHeight, listWindow->choiceCount);
    }
}
