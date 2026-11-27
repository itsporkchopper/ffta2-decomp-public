#include "types.h"

typedef struct MessageWindowTextInputPrefixView { u8 pad0[2]; u16 textByteCount; s32 textAddress; s32 w8; u8 ownsTextBuffer : 1; } MessageWindowTextInputPrefixView;
typedef struct MessageWindowTextAccessView {
    u8 pad0[0x198];
    s32 f198;
    u8 pad19c[0x274 - 0x19c];
    void *window;
    u8 pad278[0x28c - 0x278];
    s32 textTimer;
    s32 revealDelayMode;
    u8 pad294[0x338 - 0x294];
    void *destroyTextCallback, *buildNextPageCallback, *isTextRevealCompleteCallback, *setTextVisibleCallback, *isGlyphRevealCompleteCallback, *fastForwardTextCallback;
    u32 ownsRemainingTextBuffer : 1;
    u32 textAdvanceInputSuppressed : 1;
    u32 choiceCancellationDisabled : 1;
} MessageWindowTextAccessView;
extern void Obj_ResetWindowTextState(void *textState);
extern void Obj_BuildWindowTextPage(MessageWindowTextAccessView *window, void *pageState, s32 sourceTextAddress, s32 sourceByteCount, s32 initializeRemainingBuffer, s32 d);
extern void Obj_DestroyMessageWindowTextObjects(void);
extern void Obj_BuildNextMessageWindowTextPage(void);
extern void Obj_IsMessageWindowTextRevealComplete(void);
extern void Obj_SetMessageWindowTextVisible(void);
extern void Obj_IsMessageWindowGlyphRevealComplete(void);
extern void Obj_FastForwardMessageText(void);

void Obj_SetMessageWindowText(MessageWindowTextAccessView *window, MessageWindowTextInputPrefixView *textInput, s32 revealDelayMode)
{
    u32 savedTextAdvanceInputSuppressed = window->textAdvanceInputSuppressed;
    Obj_ResetWindowTextState(&window->window);
    window->textTimer = 5;
    window->window = window;
    window->f198 = textInput->w8;
    window->revealDelayMode = revealDelayMode;
    window->ownsRemainingTextBuffer = textInput->ownsTextBuffer;
    window->choiceCancellationDisabled = 1;
    window->textAdvanceInputSuppressed = savedTextAdvanceInputSuppressed;
    window->destroyTextCallback = Obj_DestroyMessageWindowTextObjects;
    window->buildNextPageCallback = Obj_BuildNextMessageWindowTextPage;
    window->isTextRevealCompleteCallback = Obj_IsMessageWindowTextRevealComplete;
    window->setTextVisibleCallback = Obj_SetMessageWindowTextVisible;
    window->isGlyphRevealCompleteCallback = Obj_IsMessageWindowGlyphRevealComplete;
    window->fastForwardTextCallback = Obj_FastForwardMessageText;
    Obj_BuildWindowTextPage(window, &window->window, textInput->textAddress, textInput->textByteCount, 1, 0);
}
