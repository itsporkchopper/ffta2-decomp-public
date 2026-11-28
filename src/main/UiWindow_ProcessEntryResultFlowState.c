#include "types.h"

typedef struct {
    s32 b0 : 1;
    s32 b1 : 1;
    s32 presentGroupAsOne : 1;
    s32 messageImageResultEnabled : 1;
} EntryResultProcessControlBitsView;

typedef struct {
    u8 pad[0x7c];
    u8 flowState;
    u8 stateDelayCount;
    u8 entryIndex;
    u8 entryCount;
    u8 pad80[0x10];
    u8 b90;
    u8 pad91[7];
    u16 resultGroupEntryId;
    u8 pad9a[3];
    u8 groupSummaryState;
    u8 pad9e[6];
    EntryResultProcessControlBitsView flowControlFlags;
    s32 segmentedTextSequenceHost;
    s32 entryResultsListWindow;
    s32 unitGrowthResultsWindow;
    s32 resourceLoadRequest;
} EntryResultProcessWindowView;

typedef struct {
    u8 pad[0x2c];
    u8 messageImageId;
} EntryResultMessageImageDefinitionPrefixView;

extern s32 UiObj_DestroyIfClosed(s32);
extern void MenuWidget_SetEntryResultBonusSelector(s32);
extern void MenuWidget_ApplyEntryGroupResultCountdown(u16);
extern EntryResultMessageImageDefinitionPrefixView *SystemData_GetMenuEntryDefinition(u16);
extern void MenuWidget_AssignMessageImageOrderIfAbsentAndSetFlag(s32);
extern s32 ResourceLoad_ReleaseAndRestoreDisplacedCommonBanks(s32);
extern void UiObj_RequestDestroy(EntryResultProcessWindowView *);

s32 UiWindow_ProcessEntryResultFlowState(EntryResultProcessWindowView *self)
{
    switch (self->flowState) {
    case 2:
        if (self->stateDelayCount != 0) {
            self->stateDelayCount--;
            return 0;
        }
        if (self->entryCount == 0) {
            return 7;
        }
        if (self->flowControlFlags.presentGroupAsOne != 0) {
            if (self->flowControlFlags.b1 == 0) {
                self->stateDelayCount = 0;
                return 2;
            }
        }
        self->entryIndex = 0;
        self->b90 = 4;
        return 3;
    case 3:
        self->segmentedTextSequenceHost = UiObj_DestroyIfClosed(self->segmentedTextSequenceHost);
        if (self->segmentedTextSequenceHost != 0) {
            break;
        }
        if (self->flowControlFlags.presentGroupAsOne != 0) {
            self->entryIndex = self->entryCount;
        } else {
            self->entryIndex = self->entryIndex + 1;
        }
        if (self->entryIndex < self->entryCount) {
            self->stateDelayCount = 10;
            return 4;
        }
        if (self->flowControlFlags.b1 == 0) {
            return 2;
        }
        switch (self->groupSummaryState) {
        case 2:
        case 3:
            return 5;
        }
        return 6;
    case 4:
        if (self->stateDelayCount == 0) {
            return 3;
        }
        self->stateDelayCount--;
        return 0;
    case 5:
        self->entryResultsListWindow = UiObj_DestroyIfClosed(self->entryResultsListWindow);
        if (self->entryResultsListWindow != 0) {
            break;
        }
        return 6;
    case 6:
        MenuWidget_SetEntryResultBonusSelector(0);
        MenuWidget_ApplyEntryGroupResultCountdown(self->resultGroupEntryId);
        self->stateDelayCount = 0x1e;
        return 2;
    case 7:
        if (self->entryCount == 0) {
            return 0x11;
        }
        if (self->stateDelayCount != 0) {
            self->stateDelayCount--;
            return 0;
        }
        self->entryIndex = 0;
        self->b90 = 4;
        return 8;
    case 8:
        self->segmentedTextSequenceHost = UiObj_DestroyIfClosed(self->segmentedTextSequenceHost);
        if (self->segmentedTextSequenceHost != 0) {
            break;
        }
        if (self->stateDelayCount != 0) {
            self->stateDelayCount--;
        }
        if (self->stateDelayCount != 0) {
            break;
        }
        return 9;
    case 9:
        self->segmentedTextSequenceHost = UiObj_DestroyIfClosed(self->segmentedTextSequenceHost);
        if (self->segmentedTextSequenceHost != 0) {
            break;
        }
        return 0xa;
    case 10:
        self->unitGrowthResultsWindow = UiObj_DestroyIfClosed(self->unitGrowthResultsWindow);
        if (self->unitGrowthResultsWindow != 0) {
            break;
        }
        if (self->flowControlFlags.presentGroupAsOne != 0) {
            self->entryIndex = self->entryCount;
        } else {
            self->entryIndex = self->entryIndex + 1;
        }
        if (self->entryIndex >= self->entryCount) {
            return 0xc;
        }
        self->stateDelayCount = 10;
        return 0xb;
    case 11:
        if (self->stateDelayCount == 0) {
            return 9;
        }
        self->stateDelayCount--;
        return 0;
    case 12:
        self->segmentedTextSequenceHost = UiObj_DestroyIfClosed(self->segmentedTextSequenceHost);
        if (self->segmentedTextSequenceHost != 0) {
            break;
        }
        switch (self->groupSummaryState) {
        case 2:
        case 3:
            return 0xd;
        }
        return 0x10;
    case 13:
        self->entryResultsListWindow = UiObj_DestroyIfClosed(self->entryResultsListWindow);
        if (self->entryResultsListWindow != 0) {
            break;
        }
        return 0xe;
    case 14:
        if (self->flowControlFlags.messageImageResultEnabled == 0) {
            return 0x10;
        }
        if (self->stateDelayCount != 0) {
            self->stateDelayCount--;
        }
        if (self->stateDelayCount != 0) {
            break;
        }
        return 0xf;
    case 15:
        self->segmentedTextSequenceHost = UiObj_DestroyIfClosed(self->segmentedTextSequenceHost);
        if (self->segmentedTextSequenceHost != 0) {
            break;
        }
        return 0x10;
    case 16: {
        EntryResultMessageImageDefinitionPrefixView *entryDefinition = SystemData_GetMenuEntryDefinition(self->resultGroupEntryId);
        if (self->flowControlFlags.messageImageResultEnabled != 0) {
            if (entryDefinition->messageImageId != 0xff) {
                MenuWidget_AssignMessageImageOrderIfAbsentAndSetFlag(entryDefinition->messageImageId);
            }
        }
        MenuWidget_ApplyEntryGroupResultCountdown(self->resultGroupEntryId);
        self->stateDelayCount = 0x1e;
        return 7;
    }
    case 17:
        if (self->entryCount == 0) {
            return 0x13;
        }
        if (self->stateDelayCount == 0) {
            return 0x12;
        }
        self->stateDelayCount--;
        return 0;
    case 18:
        self->segmentedTextSequenceHost = UiObj_DestroyIfClosed(self->segmentedTextSequenceHost);
        if (self->segmentedTextSequenceHost != 0) {
            break;
        }
        self->stateDelayCount = 0x1e;
        return 0x11;
    case 19:
        if (self->resourceLoadRequest != 0) {
            self->resourceLoadRequest = ResourceLoad_ReleaseAndRestoreDisplacedCommonBanks(self->resourceLoadRequest);
        }
        if (self->resourceLoadRequest == 0) {
            UiObj_RequestDestroy(self);
        }
        return 0x14;
    case 0:
    case 1:
    case 20:
        break;
    }
    return 0;
}
