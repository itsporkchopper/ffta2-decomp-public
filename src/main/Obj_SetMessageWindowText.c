#include "obj_window.h"

typedef struct MessageWindowTextInputPrefixView { u8 pad0[2]; u16 textByteCount; s32 textAddress; s32 w8; u8 ownsTextBuffer : 1; } MessageWindowTextInputPrefixView;
extern void Obj_ResetWindowTextState(ObjWindowTextState *textState);
extern void Obj_BuildWindowTextPage(ObjMessageWindow *window, ObjWindowTextState *pageState, s32 sourceTextAddress, s32 sourceByteCount, s32 initializeRemainingBuffer, s32 flag);
extern void Obj_DestroyMessageWindowTextObjects(ObjWindow *window);
extern void Obj_BuildNextMessageWindowTextPage(ObjWindow *window);
extern s32 Obj_IsMessageWindowTextRevealComplete(ObjWindow *window);
extern void Obj_SetMessageWindowTextVisible(ObjWindow *window, s32 visible);
extern s32 Obj_IsMessageWindowGlyphRevealComplete(ObjWindow *window, s32 rowIndex, s32 rowByteIndex);
extern void Obj_FastForwardMessageText(ObjWindow *window);

void Obj_SetMessageWindowText(ObjMessageWindow *window, MessageWindowTextInputPrefixView *textInput, s32 revealDelayMode)
{
    u32 savedTextAdvanceInputSuppressed = window->text.textAdvanceInputSuppressed;
    Obj_ResetWindowTextState(&window->text);
    window->text.timer = 5;
    window->text.window = &window->base;
    window->base.unk_198 = textInput->w8;
    window->text.revealDelayMode = revealDelayMode;
    window->text.ownsTextBuffer = textInput->ownsTextBuffer;
    window->text.choiceCancellationDisabled = 1;
    window->text.textAdvanceInputSuppressed = savedTextAdvanceInputSuppressed;
    window->text.destroyTextCallback = Obj_DestroyMessageWindowTextObjects;
    window->text.buildNextPageCallback = Obj_BuildNextMessageWindowTextPage;
    window->text.isTextRevealCompleteCallback = Obj_IsMessageWindowTextRevealComplete;
    window->text.setTextVisibleCallback = Obj_SetMessageWindowTextVisible;
    window->text.isGlyphRevealCompleteCallback = Obj_IsMessageWindowGlyphRevealComplete;
    window->text.fastForwardTextCallback = Obj_FastForwardMessageText;
    Obj_BuildWindowTextPage(window, &window->text, textInput->textAddress, textInput->textByteCount, 1, 0);
}
