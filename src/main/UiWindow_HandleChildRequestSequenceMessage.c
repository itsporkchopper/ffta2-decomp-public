#include "types.h"

typedef struct { s32 cmd; s32 f4; s32 f8; } Cfg;
typedef struct { s32 cmd; s32 f4; s32 f8; } Msg;
typedef struct { u8 pad[0x7c]; s32 callbackHostAddress; u8 pad2[0x10]; s32 messageRequest; } O;
extern struct { s32 f0; O *childRequestSequenceWindow; } gUiWindows;
extern void UiWindow_ResetRequestState(O *);
extern void UiWindow_BuildChildRequestSequence(O *, s32);
extern void UiSequence_ProcessCommands(O *);
extern s32 UiObj_CallHandler(s32, Cfg *);
extern void UiWindow_SetRequestMessageId(s32, s32);
extern s32 UiSequence_GetCurrentCommandType(O *);
extern void UiSequence_AdvanceCommand(O *);
extern s32 Stub_ReturnZero(O *, s32);

s32 UiWindow_HandleChildRequestSequenceMessage(O *self, Msg *message)
{
    Cfg ca;
    Cfg cb;
    Cfg cc;
    s32 resultMessageId;

    switch (message->cmd) {
    case 1:
        gUiWindows.childRequestSequenceWindow = self;
        UiWindow_ResetRequestState(self);
        self->callbackHostAddress = message->f4;
        UiWindow_BuildChildRequestSequence(self, message->f8);
        break;
    case 8:
        UiSequence_ProcessCommands(self);
        break;
    case 0xe:
        ca.cmd = 0xe;
        ca.f4 = message->f4;
        ca.f8 = message->f8;
        return UiObj_CallHandler(self->callbackHostAddress, &ca);
    case 0xf:
        cb.cmd = 0xf;
        cb.f4 = message->f4;
        cb.f8 = message->f8;
        resultMessageId = UiObj_CallHandler(self->callbackHostAddress, &cb);
        if (resultMessageId != 0 && self->messageRequest != 0) {
            UiWindow_SetRequestMessageId(self->messageRequest, (u16)resultMessageId);
        }
        break;
    case 0x10:
    case 0x11:
        if (UiSequence_GetCurrentCommandType(self) == 4) {
            if (((volatile Msg *)message)->cmd == 0x10) {
                cc.cmd = 0x10;
            } else {
                cc.cmd = 0x11;
            }
            cc.f4 = message->f4;
            cc.f8 = message->f8;
            if (UiObj_CallHandler(self->callbackHostAddress, &cc) != 0) {
                UiSequence_AdvanceCommand(self);
            }
        }
        break;
    case 2:
        gUiWindows.childRequestSequenceWindow = 0;
        break;
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}
