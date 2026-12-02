#include "resource_load_descriptor.h"

typedef struct { u8 pad[0xac]; u8 sequenceState; u8 pad2[3]; s32 fb0; s32 resourceLoadRequest; s32 fb8; } BattleStartTextSequenceWindowView;
typedef struct { s32 cmd; s32 f4; s32 f8; } Msg;
extern struct { u8 pad[0x3c]; BattleStartTextSequenceWindowView *battleStartTextSequenceWindow; } gUiWindows;
extern const ResourceLoadDescriptor gUiWindowBattleStartTextSequenceLoadDescriptors[3];
extern char abs_00000172[];
extern void UiWindow_ResetRequestState(BattleStartTextSequenceWindowView *);
extern void MI_CpuCopy8(s32, void *, s32);
extern void SaveData_SetFlag(u16, s32);
extern void SaveData_SetByteVariable(s32, s32);
extern void UiWindow_BuildBattleStartTextSequence(BattleStartTextSequenceWindowView *);
extern s32 UiSequence_ProcessCommands(BattleStartTextSequenceWindowView *);
extern void ResourceLoad_RequestDestroy(s32);
extern s32 ResourceLoad_ReleaseAndRestoreDisplacedCommonBanks(s32);
extern void UiObj_RequestDestroy(BattleStartTextSequenceWindowView *);
extern s32 Stub_ReturnZero(BattleStartTextSequenceWindowView *, s32);

s32 UiWindow_HandleBattleStartTextSequenceMessage(BattleStartTextSequenceWindowView *self, Msg *message)
{
    switch (message->cmd) {
    case 1:
        UiWindow_ResetRequestState(self);
        self->sequenceState = 0;
        MI_CpuCopy8(message->f4, (u8 *)self + 0xb8, 8);
        self->fb0 = message->f8;
        if (self->fb0 == 0) {
            SaveData_SetFlag(self->fb8 + 0x654, 1);
            SaveData_SetByteVariable((s32)abs_00000172, (u8)self->fb8);
        }
        self->resourceLoadRequest = (s32)ResourceLoad_Start((u32)gUiWindowBattleStartTextSequenceLoadDescriptors, 3, (u32)self);
        gUiWindows.battleStartTextSequenceWindow = self;
        break;
    case 7:
        if (self->sequenceState == 0) {
            UiWindow_BuildBattleStartTextSequence(self);
            self->sequenceState = 1;
        } else {
            if (self->resourceLoadRequest != 0) {
                ResourceLoad_RequestDestroy(self->resourceLoadRequest);
                self->resourceLoadRequest = 0;
            }
            UiObj_RequestDestroy(self);
            self->sequenceState = 3;
        }
        break;
    case 8:
        if (self->sequenceState == 1) {
            if (UiSequence_ProcessCommands(self) != 0) {
                if (self->resourceLoadRequest != 0) {
                    self->resourceLoadRequest = ResourceLoad_ReleaseAndRestoreDisplacedCommonBanks(self->resourceLoadRequest);
                }
                if (self->resourceLoadRequest != 0) {
                    self->sequenceState = 2;
                } else {
                    UiObj_RequestDestroy(self);
                    self->sequenceState = 3;
                }
            }
        }
        break;
    case 2:
        gUiWindows.battleStartTextSequenceWindow = 0;
        break;
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}
