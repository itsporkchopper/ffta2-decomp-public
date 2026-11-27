#include "types.h"

typedef struct FramedLineTextParametersView {
    s16 positionX, positionY;
    s32 positionZ, revealDelay;
    s32 encodedText;
    u8 pad10[0x148 - 0x10];
    s32 f148;
    void *visibilityOwner;
    u8 alpha;
    u8 pad151;
    s16 vertexColor;
    u8 pad154[8];
    u8 visible : 1;
} FramedLineTextParametersView;
typedef struct FramedWindowTextLinesView {
    u8 pad0[0x10];
    s16 windowOriginX, windowOriginY;
    u16 windowWidthPixels;
    u8 pad16[0x198 - 0x16];
    s32 f198;
    u8 pad19c[0x1b0 - 0x19c];
    s32 primaryTitleSelector;
    u8 pad1b4[0x26c - 0x1b4];
    s32 glyphPaletteOffset;
    u32 fl0 : 7;
    u32 centerPrimaryText : 1;
    u8 pad274[0x300 - 0x274];
    s16 pad300[0x54 / 2];
    s16 primaryTextObjectIds[10];
    s16 secondaryTextObjectIds[10];
} FramedWindowTextLinesView;
typedef struct FramedWindowTextLinesInputView {
    u8 textLineCount;
    u8 pad1[3];
    s32 primaryTextLines[0x80];
    s32 secondaryTextLines[0x80];
    s32 f404;
} FramedWindowTextLinesInputView;
extern void Obj_ResetWindowTextState(void *textState);
extern void MI_CpuFill8(void *, u32, u32);
extern s32 Text_GetLineWidth(s32 encodedText, s32 z);
extern s16 TextObject_CreateWithGlyphUpload(FramedLineTextParametersView *textParameters);
extern void TextObject_SetAllGlyphPaletteOffsetsById(s32 textObjectId, s32 glyphPaletteOffset);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void Obj_SetFramedWindowTextLines(FramedWindowTextLinesView *framedWindow, FramedWindowTextLinesInputView *textLines)
{
    FramedLineTextParametersView textParameters;
    s32 textLineIndex;
    Obj_ResetWindowTextState((u8 *)framedWindow + 0x274);
    framedWindow->f198 = textLines->f404;
    textLineIndex = 0;
    goto cond1;
body1:
    MI_CpuFill8(&textParameters, 0, 0x160);
    textParameters.alpha = 31;
    textParameters.vertexColor = 0x7fff;
    textParameters.visible = 1;
    textParameters.visible = 0;
    textParameters.revealDelay = 0;
    textParameters.encodedText = textLines->primaryTextLines[textLineIndex];
    textParameters.f148 = framedWindow->f198;
    textParameters.visibilityOwner = framedWindow;
    if (framedWindow->centerPrimaryText == 0) {
        textParameters.positionX = framedWindow->windowOriginX + 8;
    } else {
        s32 textWidthPixels = Text_GetLineWidth(textParameters.encodedText, 0);
        s32 remainingWidthPixels = framedWindow->windowWidthPixels - textWidthPixels;
        textParameters.positionX = framedWindow->windowOriginX + remainingWidthPixels / 2;
    }
    if (framedWindow->primaryTitleSelector == 0) {
        textParameters.positionY = framedWindow->windowOriginY + 4 + textLineIndex * 16;
    } else {
        textParameters.positionY = framedWindow->windowOriginY + 13 + textLineIndex * 16;
    }
    textParameters.positionZ = -100;
    framedWindow->primaryTextObjectIds[textLineIndex] = TextObject_CreateWithGlyphUpload(&textParameters);
    if (textLines->secondaryTextLines[textLineIndex] != 0) {
        textParameters.encodedText = textLines->secondaryTextLines[textLineIndex];
        textParameters.positionX = framedWindow->windowOriginX + 8;
        framedWindow->secondaryTextObjectIds[textLineIndex] = TextObject_CreateWithGlyphUpload(&textParameters);
    }
    textLineIndex++;
cond1:
    if (textLineIndex < textLines->textLineCount) goto body1;
    textLineIndex = 0;
    goto cond2;
body2:
    if (framedWindow->primaryTextObjectIds[textLineIndex] != -1) TextObject_SetAllGlyphPaletteOffsetsById(framedWindow->primaryTextObjectIds[textLineIndex], framedWindow->glyphPaletteOffset);
    if (framedWindow->secondaryTextObjectIds[textLineIndex] != -1) TextObject_SetAllGlyphPaletteOffsetsById(framedWindow->secondaryTextObjectIds[textLineIndex], framedWindow->glyphPaletteOffset);
    textLineIndex++;
cond2:
    if (textLineIndex < 10) goto body2;
}
