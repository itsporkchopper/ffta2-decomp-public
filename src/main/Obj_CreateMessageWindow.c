#include "obj_window.h"
typedef struct { u32 b0 : 1; u32 b1 : 1; u32 b2 : 1; u32 b3 : 1; u32 b4 : 1; u32 b5 : 1; u32 b6 : 1; u32 b7 : 1; u32 cancelButtonAdvancesText : 1; u32 b9 : 1; u32 touchTextAdvanceDisabled : 1; u32 rest : 21; } Bits;
typedef struct { u8 pad[0x1c]; s32 revealDelayMode; Bits creationControlBits; } MessageWindowCreationParameterPrefixView;
typedef struct { ObjFramedWindow *window; u8 *textInput; s32 revealDelayMode; Bits textSetupControlBits; } MessageWindowTextSetupView;

extern ObjFramedWindow *Obj_CreateFramedWindow(MessageWindowCreationParameterPrefixView *windowParameters, s32 contentWidthPixels, s32 contentLineCount);
extern void Obj_SetFramedWindowText(MessageWindowTextSetupView *textSetup);

s32 Obj_CreateMessageWindow(MessageWindowCreationParameterPrefixView *windowParameters, u8 *textInput)
{
    ObjFramedWindow *window;
    MessageWindowTextSetupView textSetup;
    if (textInput != 0) window = Obj_CreateFramedWindow(windowParameters, textInput[0], textInput[1]);
    else window = Obj_CreateFramedWindow(windowParameters, 0, 0);
    window->showTextOnOpenMode = 0;
    if (textInput != 0) {
        textSetup.window = window;
        textSetup.textInput = textInput;
        textSetup.revealDelayMode = windowParameters->revealDelayMode;
        textSetup.textSetupControlBits.b0 = windowParameters->creationControlBits.b3;
        textSetup.textSetupControlBits.b1 = windowParameters->creationControlBits.b4;
        textSetup.textSetupControlBits.b2 = windowParameters->creationControlBits.touchTextAdvanceDisabled;
        Obj_SetFramedWindowText(&textSetup);
    }
    window->text.cancelButtonAdvancesText = windowParameters->creationControlBits.cancelButtonAdvancesText;
    window->text.touchTextAdvanceDisabled = windowParameters->creationControlBits.touchTextAdvanceDisabled;
    return window->base.id;
}
