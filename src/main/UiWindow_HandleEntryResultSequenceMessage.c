#include "types.h"

typedef struct {
    u8 pad[0x7c];
    u8 flowState;
    u8 stateDelayCount;
    u8 pad7e[0x26];
    s32 flowControlFlags;
    s32 segmentedTextSequenceHost;
    s32 entryResultsListWindow;
    s32 unitGrowthResultsWindow;
    s32 resourceLoadRequest;
} EntryResultSequenceWindowView;

typedef struct {
    s32 messageId;
} EntryResultSequenceMessagePrefixView;

extern struct { u32 pad[1]; EntryResultSequenceWindowView *sequenceObject; } gUiWindowEntryUnitGrowthResultsFlowMode;
extern const char gUiWindowEntryResultSequenceLoadDescriptors[];
extern s32 ResourceLoad_Start(const char *, s32, EntryResultSequenceWindowView *);
extern void UiObj_SetRect(EntryResultSequenceWindowView *, s32, s32, s32, s32);
extern void UiObj_ShowTree(EntryResultSequenceWindowView *);
extern void UiObj_RequestDestroy(EntryResultSequenceWindowView *);
extern void ResourceLoad_RequestDestroy(s32);
extern void UiWindow_EnterEntryResultFlowState(EntryResultSequenceWindowView *, s32);
extern s32 UiWindow_ProcessEntryResultFlowState(EntryResultSequenceWindowView *);
extern s32 Stub_ReturnZero(EntryResultSequenceWindowView *, s32);

s32 UiWindow_HandleEntryResultSequenceMessage(EntryResultSequenceWindowView *self, EntryResultSequenceMessagePrefixView *message)
{
    switch (message->messageId) {
    case 1:
        self->stateDelayCount = 0;
        self->flowControlFlags = 0;
        self->segmentedTextSequenceHost = 0;
        self->entryResultsListWindow = 0;
        self->unitGrowthResultsWindow = 0;
        self->resourceLoadRequest = ResourceLoad_Start(gUiWindowEntryResultSequenceLoadDescriptors, 0x11, self);
        self->flowState = 1;
        UiObj_SetRect(self, 0, 0, 0x100, 0xc0);
        gUiWindowEntryUnitGrowthResultsFlowMode.sequenceObject = self;
        break;
    case 7:
        if (self->flowState == 1) {
            UiObj_ShowTree(self);
        } else {
            if (self->resourceLoadRequest != 0) {
                ResourceLoad_RequestDestroy(self->resourceLoadRequest);
                self->resourceLoadRequest = 0;
            }
            UiObj_RequestDestroy(self);
            self->flowState = 0x14;
        }
        break;
    case 5:
        UiWindow_EnterEntryResultFlowState(self, 2);
        break;
    case 8: {
        s32 nextFlowState = UiWindow_ProcessEntryResultFlowState(self);
        if (nextFlowState != 0) {
            UiWindow_EnterEntryResultFlowState(self, nextFlowState);
        }
        break;
    }
    case 2:
        gUiWindowEntryUnitGrowthResultsFlowMode.sequenceObject = 0;
        break;
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}
