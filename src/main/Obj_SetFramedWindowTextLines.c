#include "obj_window.h"

typedef struct FramedLineTextParametersView {
    s16 positionX, positionY;
    s32 positionZ, revealDelay;
    s32 encodedText;
    u8 pad10[0x148 - 0x10];
    s32 glyphBuildArgument;
    void *visibilityOwner;
    u8 alpha;
    u8 pad151;
    s16 vertexColor;
    u8 pad154[8];
    u8 visible : 1;
} FramedLineTextParametersView;
typedef struct FramedWindowTextLinesInputView {
    u8 textLineCount;
    u8 pad1[3];
    s32 primaryTextLines[0x80];
    s32 secondaryTextLines[0x80];
    s32 f404;
} FramedWindowTextLinesInputView;
extern void Obj_ResetWindowTextState(ObjWindowTextState *textState);
extern void MI_CpuFill8(void *, u32, u32);
extern s32 Text_GetLineWidth(s32 encodedText, s32 z);
extern s16 TextObject_CreateWithGlyphUpload(FramedLineTextParametersView *textParameters);
extern void TextObject_SetAllGlyphPaletteOffsetsById(s32 textObjectId, s32 glyphPaletteOffset);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void Obj_SetFramedWindowTextLines(ObjFramedWindow *framedWindow, FramedWindowTextLinesInputView *textLines)
{
    FramedLineTextParametersView textParameters;
    s32 textLineIndex;
    Obj_ResetWindowTextState(&framedWindow->text);
    framedWindow->base.unk_198 = textLines->f404;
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
    textParameters.glyphBuildArgument = framedWindow->base.unk_198;
    textParameters.visibilityOwner = framedWindow;
    if (framedWindow->base.textCentered == 0) {
        textParameters.positionX = framedWindow->base.x + 8;
    } else {
        s32 textWidthPixels = Text_GetLineWidth(textParameters.encodedText, 0);
        s32 remainingWidthPixels = framedWindow->base.width - textWidthPixels;
        textParameters.positionX = framedWindow->base.x + remainingWidthPixels / 2;
    }
    if (framedWindow->base.titles[0].titleSelector == 0) {
        textParameters.positionY = framedWindow->base.y + 4 + textLineIndex * 16;
    } else {
        textParameters.positionY = framedWindow->base.y + 13 + textLineIndex * 16;
    }
    textParameters.positionZ = -100;
    framedWindow->primaryLineTextObjectIds[textLineIndex] = TextObject_CreateWithGlyphUpload(&textParameters);
    if (textLines->secondaryTextLines[textLineIndex] != 0) {
        textParameters.encodedText = textLines->secondaryTextLines[textLineIndex];
        textParameters.positionX = framedWindow->base.x + 8;
        framedWindow->secondaryLineTextObjectIds[textLineIndex] = TextObject_CreateWithGlyphUpload(&textParameters);
    }
    textLineIndex++;
cond1:
    if (textLineIndex < textLines->textLineCount) goto body1;
    textLineIndex = 0;
    goto cond2;
body2:
    if (framedWindow->primaryLineTextObjectIds[textLineIndex] != -1) TextObject_SetAllGlyphPaletteOffsetsById(framedWindow->primaryLineTextObjectIds[textLineIndex], framedWindow->base.glyphPaletteOffset);
    if (framedWindow->secondaryLineTextObjectIds[textLineIndex] != -1) TextObject_SetAllGlyphPaletteOffsetsById(framedWindow->secondaryLineTextObjectIds[textLineIndex], framedWindow->base.glyphPaletteOffset);
    textLineIndex++;
cond2:
    if (textLineIndex < 10) goto body2;
}
