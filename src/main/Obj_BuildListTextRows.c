#include "types.h"
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#pragma opt_propagation off
#pragma opt_strength_reduction off

extern void MI_CpuFill8(void *destination, s32 fillByte, s32 byteCount);
extern s32 Text_GetLineWidth(s32 text, s32 b);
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
    u16 h[0x40];
    u8 pad1[0x508 - 0x488];
    s32 textAllocationHeapId;
    Fl f50c;
} ListTextRowsInputView;

typedef struct {
    u8 pad0[0x10];
    s16 x;
    s16 y;
    u16 w;
    u8 pad1[0x198 - 0x16];
    s32 f198;
    u8 pad2[0x1b0 - 0x19c];
    s32 primaryTitleSelector;
    u8 pad3[0x20c - 0x1b4];
    s32 f20c;
    u8 pad4[0x264 - 0x210];
    u8 f264;
    u8 pad5[0x274 - 0x265];
    void *primaryTextObjects[0x80];
    void *secondaryTextObjects[0x80];
    u8 pad6[0x67c - 0x674];
    s32 listLayoutMode;
    s32 pad680;
    s32 frameStyleSelector;
    s32 f688;
    u8 rowCount;
    u8 visibleRowCount;
    u8 selectedChoiceIndex;
    u8 selectionRowWithinView;
    u8 pad7[8];
    u8 scrollbarEnabled;
    u8 scrollbarTrackHeight;
    u8 f69a;
    u8 pad8[0x79c - 0x69b];
    u8 fl[0x80];
    u8 pad9[0x81c - 0x81c];
    s32 *rowGlyphDestinations;
} ListTextRowsWindowView;

typedef struct {
    u8 columnGapPixels;
    u8 rightPaddingPixels;
    s16 secondaryGlyphCountFloor;
} ListTextColumnLayoutArguments;

void Obj_BuildListTextRows(ListTextRowsWindowView *listWindow, ListTextRowsInputView *rowInputs, s32 secondaryTextAlignmentMode, ListTextColumnLayoutArguments columnLayoutArguments)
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
    secondaryGlyphCountFloor = columnLayoutArguments.secondaryGlyphCountFloor;
    maxSecondaryGlyphCount = -1;
    maxPrimaryTextWidth = 0;
    pb = columnLayoutArguments.rightPaddingPixels;
    columnGapPixels = columnLayoutArguments.columnGapPixels;
    extraTextInsetX = 0;
    if (secondaryGlyphCountFloor != 0) maxSecondaryGlyphCount = secondaryGlyphCountFloor;
    listWindow->f688 = maxPrimaryTextWidth;
    listWindow->f198 = rowInputs->f404;
    listWindow->rowCount = rowInputs->rowCount;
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
    if (i < listWindow->rowCount) goto b1;
    i = 0;
    goto c2;
b2:
    {
        z = listWindow->selectedChoiceIndex - listWindow->selectionRowWithinView;
        MI_CpuFill8(&textParameters, 0, 0x160);
        textParameters.alpha = 0x1f;
        textParameters.vertexColor = 0x7fff;
        textParameters.f15c.f0 = 1;
        textParameters.f15c.f3 = rowInputs->f50c.f1;
        textParameters.allocationHeapId = rowInputs->textAllocationHeapId;
        if (i >= listWindow->selectedChoiceIndex - listWindow->selectionRowWithinView && i <= (listWindow->selectedChoiceIndex - listWindow->selectionRowWithinView) + listWindow->visibleRowCount) {
            textParameters.f15c.f0 = 1;
        } else {
            textParameters.f15c.f0 = 0;
        }
        textParameters.revealDelay = 0;
        textParameters.textOrFormattedValue = rowInputs->primaryTextInputs[i];
        textParameters.f148 = listWindow->f198;
        textParameters.visibilityOwner = listWindow;
        textParameters.x = listWindow->x + 0x10 + extraTextInsetX;
        if (listWindow->listLayoutMode == 0) {
            s32 t1;
            s32 t0;
            if (listWindow->frameStyleSelector == 0) {
                t1 = 2;
                t0 = 0xe;
            } else {
                t1 = 4;
                t0 = 0xd;
            }
            if (listWindow->primaryTitleSelector == 0) {
                textParameters.y = listWindow->y + t1 + i * 16 - z * 16;
            } else if (listWindow->f20c == 0 || i < listWindow->f264) {
                textParameters.y = listWindow->y + t0 + i * 16 - z * 16;
            } else {
                textParameters.y = listWindow->y + t0 * 2 + i * 16 - z * 16;
            }
        } else if (listWindow->listLayoutMode == 1) {
            if (i == 0) textParameters.y = listWindow->y + 0xe - z * 16;
            else textParameters.y = listWindow->y + 0x12 + i * 16 - z * 16;
        } else if (listWindow->listLayoutMode == 2) {
            textParameters.y = listWindow->y + 0x11 + i * 16 - z * 16;
        }
        textParameters.positionZ = -300;
        listWindow->primaryTextObjects[i] = TextObject_CreateFromParametersThunk(&textParameters);
        activeGlyphCount = TextObject_CountActiveGlyphSlots(listWindow->primaryTextObjects[i]);
        if (maxPrimaryGlyphCount < activeGlyphCount) maxPrimaryGlyphCount = activeGlyphCount;
        if (rowInputs->secondaryTextOrValues[i] != 0) {
            textParameters.textOrFormattedValue = rowInputs->secondaryTextOrValues[i];
            textParameters.f15c.f2 = rowInputs->f50c.f0;
            textParameters.f15c.f0 = 1;
            switch (*(s32 *)&secondaryTextAlignmentMode) {
            case 1:
                textParameters.x = listWindow->x + 0x10 + extraTextInsetX + maxPrimaryTextWidth + columnGapPixels;
                break;
            case 2: {
                s32 secondaryTextWidth;
                if (textParameters.f15c.f2 == 1) secondaryTextWidth = Text_GetFormattedValueWidth(rowInputs->secondaryTextOrValues[i]);
                else secondaryTextWidth = Text_GetLineWidth(rowInputs->secondaryTextOrValues[i], 0);
                if (listWindow->visibleRowCount < rowInputs->rowCount) textParameters.x = listWindow->x + listWindow->w - 0x12 - pb - secondaryTextWidth;
                else textParameters.x = listWindow->x + listWindow->w - 8 - pb - secondaryTextWidth;
                break;
            }
            }
            listWindow->secondaryTextObjects[i] = TextObject_CreateFromParametersThunk(&textParameters);
            listWindow->fl[i] |= 2;
            activeGlyphCount = TextObject_CountActiveGlyphSlots(listWindow->secondaryTextObjects[i]);
            if (maxSecondaryGlyphCount < activeGlyphCount) maxSecondaryGlyphCount = activeGlyphCount;
        }
        *(u16 *)((u8 *)listWindow + 0x69c + i * 2) = rowInputs->h[i];
    }
    i++;
c2:
    if (i < listWindow->rowCount) goto b2;
    {
        if (maxPrimaryGlyphCount <= 0) maxPrimaryGlyphCount = 1;
        z = listWindow->visibleRowCount + 2;
        hasScrollableRows = listWindow->rowCount > listWindow->visibleRowCount;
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
        listWindow->f69a = _s32_div_f(listWindow->visibleRowCount * listWindow->scrollbarTrackHeight, listWindow->rowCount);
    }
}
