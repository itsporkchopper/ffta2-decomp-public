#include "types.h"

typedef struct { u8 pad[0xac]; u8 st; u8 pad2[3]; s32 fb0; s32 fb4; s32 fb8; } O;
typedef struct { s32 f0; s32 f4; s32 f8; } Msg;
extern struct { u8 pad[0x3c]; O *f3c; } gUiWindows;
extern const char gUiWindowBattleStartTextSequenceLoadDescriptors[];
extern char abs_00000172[];
extern void UiWindow_ResetRequestState(O *);
extern void MI_CpuCopy8(s32, void *, s32);
extern void SaveData_SetFlag(u16, s32);
extern void SaveData_SetByteVariable(s32, s32);
extern s32 ResourceLoad_Start(const char *, s32, O *);
extern void UiWindow_BuildBattleStartTextSequence(O *);
extern s32 UiSequence_ProcessCommands(O *);
extern void ResourceLoad_RequestDestroy(s32);
extern s32 ResourceLoad_ReleaseAndRestoreDisplacedCommonBanks(s32);
extern void UiObj_RequestDestroy(O *);
extern s32 Stub_ReturnZero(O *, s32);

s32 UiWindow_HandleBattleStartTextSequenceMessage(O *self, Msg *m)
{
    switch (m->f0) {
    case 1:
        UiWindow_ResetRequestState(self);
        self->st = 0;
        MI_CpuCopy8(m->f4, (u8 *)self + 0xb8, 8);
        self->fb0 = m->f8;
        if (self->fb0 == 0) {
            SaveData_SetFlag(self->fb8 + 0x654, 1);
            SaveData_SetByteVariable((s32)abs_00000172, (u8)self->fb8);
        }
        self->fb4 = ResourceLoad_Start(gUiWindowBattleStartTextSequenceLoadDescriptors, 3, self);
        gUiWindows.f3c = self;
        break;
    case 7:
        if (self->st == 0) {
            UiWindow_BuildBattleStartTextSequence(self);
            self->st = 1;
        } else {
            if (self->fb4 != 0) {
                ResourceLoad_RequestDestroy(self->fb4);
                self->fb4 = 0;
            }
            UiObj_RequestDestroy(self);
            self->st = 3;
        }
        break;
    case 8:
        if (self->st == 1) {
            if (UiSequence_ProcessCommands(self) != 0) {
                if (self->fb4 != 0) {
                    self->fb4 = ResourceLoad_ReleaseAndRestoreDisplacedCommonBanks(self->fb4);
                }
                if (self->fb4 != 0) {
                    self->st = 2;
                } else {
                    UiObj_RequestDestroy(self);
                    self->st = 3;
                }
            }
        }
        break;
    case 2:
        gUiWindows.f3c = 0;
        break;
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}
