#include "types.h"
typedef struct { u32 b0 : 1; u32 b1 : 1; u32 b2 : 1; u32 b3 : 1; u32 b4 : 1; u32 b5 : 1; u32 b6 : 1; u32 b7 : 1; u32 b8 : 1; u32 b9 : 1; u32 b10 : 1; u32 rest : 21; } Bits;
typedef struct { u8 pad[0x8]; s32 id; u8 pad1[0x350 - 0xc]; Bits textControlBits; u8 pad2[0x384 - 0x354]; s32 showTextOnOpenMode; } MessageWindowConstructorOwnerPrefixView;
typedef struct { u8 pad[0x1c]; s32 revealDelayMode; Bits creationControlBits; } MessageWindowCreationParameterPrefixView;
typedef struct { MessageWindowConstructorOwnerPrefixView *window; u8 *textInput; s32 revealDelayMode; Bits textSetupControlBits; } MessageWindowTextSetupView;

extern MessageWindowConstructorOwnerPrefixView *Obj_CreateFramedWindow(MessageWindowCreationParameterPrefixView *windowParameters, s32 contentWidthPixels, s32 contentLineCount);
extern void Obj_SetFramedWindowText(MessageWindowTextSetupView *textSetup);

s32 Obj_CreateMessageWindow(MessageWindowCreationParameterPrefixView *windowParameters, u8 *textInput)
{
    MessageWindowConstructorOwnerPrefixView *window;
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
        textSetup.textSetupControlBits.b2 = windowParameters->creationControlBits.b10;
        Obj_SetFramedWindowText(&textSetup);
    }
    window->textControlBits.b3 = windowParameters->creationControlBits.b8;
    window->textControlBits.b4 = windowParameters->creationControlBits.b10;
    return window->id;
}
