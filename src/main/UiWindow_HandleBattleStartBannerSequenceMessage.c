#include "types.h"

typedef struct { u8 pad[0xac]; u8 st; u8 pad2[3]; s32 fb0; } O;
typedef struct { s32 f0; s32 f4; } Msg;
extern struct { u8 pad[0x40]; O *f40; } gUiWindows;
extern const char gUiWindowBattleStartBannerSequenceLoadDescriptor[];
extern void UiWindow_ResetRequestState(O *);
extern void MI_CpuCopy8(s32, void *, s32);
extern s32 ResourceLoad_Start(const char *, s32, O *);
extern void UiWindow_BuildBattleStartBannerSequence(O *);
extern s32 UiSequence_ProcessCommands(O *);
extern void ResourceLoad_RequestDestroy(s32);
extern s32 ResourceLoad_ReleaseAndRestoreDisplacedCommonBanks(s32);
extern void UiObj_RequestDestroy(O *);
extern s32 Stub_ReturnZero(O *, s32);

s32 UiWindow_HandleBattleStartBannerSequenceMessage(O *self, Msg *m)
{
    switch (m->f0) {
    case 1:
        UiWindow_ResetRequestState(self);
        MI_CpuCopy8(m->f4, (u8 *)self + 0xb4, 8);
        self->st = 0;
        self->fb0 = ResourceLoad_Start(gUiWindowBattleStartBannerSequenceLoadDescriptor, 1, self);
        gUiWindows.f40 = self;
        break;
    case 7:
        if (self->st == 0) {
            UiWindow_BuildBattleStartBannerSequence(self);
            self->st = 1;
        } else {
            if (self->fb0 != 0) {
                ResourceLoad_RequestDestroy(self->fb0);
                self->fb0 = 0;
            }
            UiObj_RequestDestroy(self);
            self->st = 3;
        }
        break;
    case 8:
        if (self->st == 1) {
            if (UiSequence_ProcessCommands(self) != 0) {
                if (self->fb0 != 0) {
                    self->fb0 = ResourceLoad_ReleaseAndRestoreDisplacedCommonBanks(self->fb0);
                }
                if (self->fb0 != 0) {
                    self->st = 2;
                } else {
                    UiObj_RequestDestroy(self);
                    self->st = 3;
                }
            }
        }
        break;
    case 2:
        gUiWindows.f40 = 0;
        break;
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}
