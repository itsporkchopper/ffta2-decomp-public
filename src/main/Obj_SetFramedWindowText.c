#include "obj_window.h"

typedef struct FramedWindowTextInputPrefixView { u8 pad0[2]; u16 textByteCount; s32 textAddress; s32 w8; u8 ownsTextBuffer : 1; } FramedWindowTextInputPrefixView;
typedef struct FramedWindowTextSetupParameters { ObjFramedWindow *window; FramedWindowTextInputPrefixView *textInput; s32 revealDelayMode; u32 textAdvanceInputSuppressed : 1; u32 choiceCancellationDisabled : 1; u32 touchTextAdvanceDisabled : 1; } FramedWindowTextSetupParameters;
extern void Obj_ResetWindowTextState(ObjWindowTextState *textState);
extern void Obj_BuildWindowTextPage(ObjFramedWindow *window, ObjWindowTextState *pageState, s32 sourceTextAddress, s32 sourceByteCount, s32 initializeRemainingBuffer, s32 useHeap8ForGlyphUpload);
extern void TextObject_SetAllGlyphPaletteOffsetsById(s32 textObjectId, s32 glyphPaletteOffset);
extern void Obj_DestroyFramedWindowTextObjects(ObjWindow *window);
extern void Obj_BuildNextFramedWindowTextPage(ObjWindow *window);
extern s32 Obj_IsFramedWindowTextRevealComplete(ObjWindow *window);
extern void Obj_SetFramedWindowTextVisible(ObjWindow *window, s32 visible);
extern s32 Obj_IsFramedWindowGlyphRevealComplete(ObjWindow *window, s32 rowIndex, s32 rowByteIndex);
extern void Obj_FastForwardFramedWindowText(ObjWindow *window);


void Obj_SetFramedWindowText(FramedWindowTextSetupParameters *setup)
{
    ObjFramedWindow *window = setup->window;
    FramedWindowTextInputPrefixView *textInput = setup->textInput;
    s32 textRowIndex;
    Obj_ResetWindowTextState(&window->text);
    window->text.timer = 0;
    window->text.window = &window->base;
    window->base.unk_198 = textInput->w8;
    window->text.ownsTextBuffer = textInput->ownsTextBuffer;
    window->text.destroyTextCallback = Obj_DestroyFramedWindowTextObjects;
    window->text.buildNextPageCallback = Obj_BuildNextFramedWindowTextPage;
    window->text.isTextRevealCompleteCallback = Obj_IsFramedWindowTextRevealComplete;
    window->text.setTextVisibleCallback = Obj_SetFramedWindowTextVisible;
    window->text.isGlyphRevealCompleteCallback = Obj_IsFramedWindowGlyphRevealComplete;
    window->text.fastForwardTextCallback = Obj_FastForwardFramedWindowText;
    window->text.revealDelayMode = setup->revealDelayMode;
    window->text.textAdvanceInputSuppressed = setup->textAdvanceInputSuppressed;
    window->text.choiceCancellationDisabled = setup->choiceCancellationDisabled;
    window->text.touchTextAdvanceDisabled = setup->touchTextAdvanceDisabled;
    Obj_BuildWindowTextPage(window, &window->text, textInput->textAddress, textInput->textByteCount, 1, window->useHeap8ForGlyphUpload);
    textRowIndex = 0;
    goto cond;
body:
    if (window->primaryLineTextObjectIds[textRowIndex] != -1) TextObject_SetAllGlyphPaletteOffsetsById(window->primaryLineTextObjectIds[textRowIndex], window->base.glyphPaletteOffset);
    if (window->secondaryLineTextObjectIds[textRowIndex] != -1) TextObject_SetAllGlyphPaletteOffsetsById(window->secondaryLineTextObjectIds[textRowIndex], window->base.glyphPaletteOffset);
    textRowIndex++;
cond:
    if (textRowIndex < 10) goto body;
}
