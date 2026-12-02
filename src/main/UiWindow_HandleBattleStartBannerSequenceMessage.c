#include "types.h"

typedef struct { u8 pad[0xac]; u8 sequenceState; u8 pad2[3]; s32 resourceLoadRequest; } UiBattleStartBannerSequenceWindowView;
typedef struct { s32 messageId; s32 initializationParameters; } UiBattleStartBannerSequenceMessage;
extern struct { u8 pad[0x40]; UiBattleStartBannerSequenceWindowView *f40; } gUiWindows;
extern const char gUiWindowBattleStartBannerSequenceLoadDescriptor[];
extern void UiWindow_ResetRequestState(UiBattleStartBannerSequenceWindowView *);
extern void MI_CpuCopy8(s32, void *, s32);
extern s32 ResourceLoad_Start(const char *, s32, UiBattleStartBannerSequenceWindowView *);
extern void UiWindow_BuildBattleStartBannerSequence(UiBattleStartBannerSequenceWindowView *);
extern s32 UiSequence_ProcessCommands(UiBattleStartBannerSequenceWindowView *);
extern void ResourceLoad_RequestDestroy(s32);
extern s32 ResourceLoad_ReleaseAndRestoreDisplacedCommonBanks(s32);
extern void UiObj_RequestDestroy(UiBattleStartBannerSequenceWindowView *);
extern s32 Stub_ReturnZero(UiBattleStartBannerSequenceWindowView *, s32);

s32 UiWindow_HandleBattleStartBannerSequenceMessage(UiBattleStartBannerSequenceWindowView *self, UiBattleStartBannerSequenceMessage *message)
{
    switch (message->messageId) {
    case 1:
        UiWindow_ResetRequestState(self);
        MI_CpuCopy8(message->initializationParameters, (u8 *)self + 0xb4, 8);
        self->sequenceState = 0;
        self->resourceLoadRequest = ResourceLoad_Start(gUiWindowBattleStartBannerSequenceLoadDescriptor, 1, self);
        gUiWindows.f40 = self;
        break;
    case 7:
        if (self->sequenceState == 0) {
            UiWindow_BuildBattleStartBannerSequence(self);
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
        gUiWindows.f40 = 0;
        break;
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}
