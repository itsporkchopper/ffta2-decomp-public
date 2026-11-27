#include "types.h"

typedef struct { s32 f0; s32 f4; s32 f8; } Cfg;
typedef struct { s32 f0; s32 f4; s32 f8; } Msg;
typedef struct { u8 pad[0x7c]; s32 f7c; u8 pad2[0x10]; s32 f90; } O;
extern struct { s32 f0; O *f4; } gUiWindows;
extern void UiWindow_ResetRequestState(O *);
extern void UiWindow_BuildChildRequestSequence(O *, s32);
extern void UiSequence_ProcessCommands(O *);
extern s32 UiObj_CallHandler(s32, Cfg *);
extern void UiWindow_SetRequestMessageId(s32, s32);
extern s32 UiSequence_GetCurrentCommandType(O *);
extern void UiSequence_AdvanceCommand(O *);
extern s32 Stub_ReturnZero(O *, s32);

s32 UiWindow_HandleChildRequestSequenceMessage(O *self, Msg *m)
{
    Cfg ca;
    Cfg cb;
    Cfg cc;
    s32 r;

    switch (m->f0) {
    case 1:
        gUiWindows.f4 = self;
        UiWindow_ResetRequestState(self);
        self->f7c = m->f4;
        UiWindow_BuildChildRequestSequence(self, m->f8);
        break;
    case 8:
        UiSequence_ProcessCommands(self);
        break;
    case 0xe:
        ca.f0 = 0xe;
        ca.f4 = m->f4;
        ca.f8 = m->f8;
        return UiObj_CallHandler(self->f7c, &ca);
    case 0xf:
        cb.f0 = 0xf;
        cb.f4 = m->f4;
        cb.f8 = m->f8;
        r = UiObj_CallHandler(self->f7c, &cb);
        if (r != 0 && self->f90 != 0) {
            UiWindow_SetRequestMessageId(self->f90, (u16)r);
        }
        break;
    case 0x10:
    case 0x11:
        if (UiSequence_GetCurrentCommandType(self) == 4) {
            if (((volatile Msg *)m)->f0 == 0x10) {
                cc.f0 = 0x10;
            } else {
                cc.f0 = 0x11;
            }
            cc.f4 = m->f4;
            cc.f8 = m->f8;
            if (UiObj_CallHandler(self->f7c, &cc) != 0) {
                UiSequence_AdvanceCommand(self);
            }
        }
        break;
    case 2:
        gUiWindows.f4 = 0;
        break;
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}
