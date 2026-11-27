#include "types.h"

typedef struct FramedWindowTextInputPrefixView { u8 pad0[2]; u16 textByteCount; s32 textAddress; s32 w8; u8 ownsTextBuffer : 1; } FramedWindowTextInputPrefixView;
typedef struct FramedWindowTextAccessView {
    u8 pad0[0x198];
    s32 f198;
    u8 pad19c[0x26c - 0x19c];
    s32 glyphPaletteOffset;
    u8 pad270[4];
    void *window;
    u8 pad278[0x28c - 0x278];
    s32 textTimer;
    s32 revealDelayMode;
    u8 pad294[0x338 - 0x294];
    void *destroyTextCallback, *buildNextPageCallback, *isTextRevealCompleteCallback, *setTextVisibleCallback, *isGlyphRevealCompleteCallback, *fastForwardTextCallback;
    u32 ownsRemainingTextBuffer : 1;
    u32 textAdvanceInputSuppressed : 1;
    u32 choiceCancellationDisabled : 1;
    u32 cancelButtonAdvancesText : 1;
    u32 touchTextAdvanceDisabled : 1;
    u8 pad354[0x38c - 0x354];
    u32 pad_b : 1;
    u32 useHeap8ForGlyphUpload : 1;
} FramedWindowTextAccessView;
typedef struct FramedWindowTextSetupParameters { FramedWindowTextAccessView *window; FramedWindowTextInputPrefixView *textInput; s32 revealDelayMode; u32 textAdvanceInputSuppressed : 1; u32 choiceCancellationDisabled : 1; u32 touchTextAdvanceDisabled : 1; } FramedWindowTextSetupParameters;
extern void Obj_ResetWindowTextState(void *pageState);
extern void Obj_BuildWindowTextPage(FramedWindowTextAccessView *window, void *pageState, s32 sourceTextAddress, s32 sourceByteCount, s32 initializeRemainingBuffer, s32 useHeap8ForGlyphUpload);
extern void TextObject_SetAllGlyphPaletteOffsetsById(s32 textObjectId, s32 glyphPaletteOffset);
extern void Obj_DestroyFramedWindowTextObjects(void);
extern void Obj_BuildNextFramedWindowTextPage(void);
extern void Obj_IsFramedWindowTextRevealComplete(void);
extern void Obj_SetFramedWindowTextVisible(void);
extern void Obj_IsFramedWindowGlyphRevealComplete(void);
extern void Obj_FastForwardFramedWindowText(void);

typedef struct FramedWindowTextObjectIdsView { u8 pad0[0x300]; s16 pad300[0x54 / 2]; s16 textObjectIds[10]; s16 secondaryTextObjectIds[10]; } FramedWindowTextObjectIdsView;

void Obj_SetFramedWindowText(FramedWindowTextSetupParameters *setup)
{
    FramedWindowTextAccessView *window = setup->window;
    FramedWindowTextInputPrefixView *textInput = setup->textInput;
    s32 textRowIndex;
    Obj_ResetWindowTextState(&window->window);
    window->textTimer = 0;
    window->window = window;
    window->f198 = textInput->w8;
    window->ownsRemainingTextBuffer = textInput->ownsTextBuffer;
    window->destroyTextCallback = Obj_DestroyFramedWindowTextObjects;
    window->buildNextPageCallback = Obj_BuildNextFramedWindowTextPage;
    window->isTextRevealCompleteCallback = Obj_IsFramedWindowTextRevealComplete;
    window->setTextVisibleCallback = Obj_SetFramedWindowTextVisible;
    window->isGlyphRevealCompleteCallback = Obj_IsFramedWindowGlyphRevealComplete;
    window->fastForwardTextCallback = Obj_FastForwardFramedWindowText;
    window->revealDelayMode = setup->revealDelayMode;
    window->textAdvanceInputSuppressed = setup->textAdvanceInputSuppressed;
    window->choiceCancellationDisabled = setup->choiceCancellationDisabled;
    window->touchTextAdvanceDisabled = setup->touchTextAdvanceDisabled;
    Obj_BuildWindowTextPage(window, &window->window, textInput->textAddress, textInput->textByteCount, 1, window->useHeap8ForGlyphUpload);
    textRowIndex = 0;
    goto cond;
body:
    if (((FramedWindowTextObjectIdsView *)window)->textObjectIds[textRowIndex] != -1) TextObject_SetAllGlyphPaletteOffsetsById(((FramedWindowTextObjectIdsView *)window)->textObjectIds[textRowIndex], window->glyphPaletteOffset);
    if (((FramedWindowTextObjectIdsView *)window)->secondaryTextObjectIds[textRowIndex] != -1) TextObject_SetAllGlyphPaletteOffsetsById(((FramedWindowTextObjectIdsView *)window)->secondaryTextObjectIds[textRowIndex], window->glyphPaletteOffset);
    textRowIndex++;
cond:
    if (textRowIndex < 10) goto body;
}
