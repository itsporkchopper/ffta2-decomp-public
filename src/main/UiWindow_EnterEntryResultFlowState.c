#include "types.h"

typedef struct {
    s32 b0 : 1;
    s32 b1 : 1;
    s32 presentGroupAsOne : 1;
    s32 messageImageResultEnabled : 1;
} EntryResultTransitionControlBitsView;

typedef struct {
    u32 useVariantOneDescriptors : 1;
} EntryResultDescriptorVariantBitsView;

typedef struct {
    u8 pad[0x7c];
    u8 flowState;
    u8 stateDelayCount;
    u8 entryIndex;
    u8 entryCount;
    u16 arr[10];
    s32 selectedResultUnitAddress;
    u16 resultGroupEntryId;
    u16 currentEntryId;
    u8 savedEntryResultCode;
    u8 pad9d[3];
    EntryResultDescriptorVariantBitsView descriptorVariantFlags;
    EntryResultTransitionControlBitsView flowControlFlags;
    s32 segmentedTextSequenceHost;
    s32 entryResultsListWindow;
    s32 unitGrowthResultsWindow;
    s32 resourceLoadRequest;
} UiEntryResultFlowStateView;

typedef struct {
    u8 pad[0x2b];
    u8 resultMessageOffset;
    u8 pad2c[0x32];
    u8 baseGrowthGain;
} UiEntryResultDefinitionView;

extern const u16 gUiWindowEntryResultInitialTextExcludedEntryIds[];
extern const char gUiWindowInitialEntryResultsLayoutKeyStorage[];
extern const char gUiWindowEntryResultGrowthLayoutKeyStorage[];
extern const char gUiWindowFinalEntryResultsLayoutKeyStorage[];
extern s32 UiWindow_BuildEntryResultGroupSelection(UiEntryResultFlowStateView *, s32);
extern void MenuWidget_AdvanceEntryResultPresentationState(u16);
extern s32 MenuWidget_GetSavedEntryResultCode(u16);
extern s32 UiWindow_SelectGroupedResultEntry(u16);
extern s32 UiWindow_SelectEntryResultUnit(u32, s32);
extern s32 UiWindow_CreateSegmentedTextSequenceHost(s32, u16 *, s32);
extern s32 ResourceLoad_GetFilePayloadByKey(s32, const char *);
extern s32 UiWindow_CreateEntryResultsList(u16, s32, s32);
extern void MenuWidget_ApplyEntryGroupStateSaveOperationsThunk(u16);
extern UiEntryResultDefinitionView *SystemData_GetMenuEntryDefinition(u16);
extern u16 *SystemData_GetEntryResourceRecord(u16);
extern s32 UiWindow_CreateEntryUnitGrowthResultsWindow(u16, s32, s32, s32, s32, s32);
extern s32 MenuWidget_CollectFilteredEntryIdsThunk(s32, u16 *, s32);
extern void MenuWidget_ApplyEntryGroupResultCountdown(u16);

void UiWindow_EnterEntryResultFlowState(UiEntryResultFlowStateView *self, s32 requestedState)
{
    if (self->flowState == requestedState) {
        return;
    }
    switch (requestedState) {
    case 2: {
        s32 groupEntryIndex;
        self->descriptorVariantFlags.useVariantOneDescriptors = 0;
        if (UiWindow_BuildEntryResultGroupSelection(self, 0) == 0) {
            break;
        }
        groupEntryIndex = 0;
        goto c2;
    b2:
        MenuWidget_AdvanceEntryResultPresentationState(self->arr[groupEntryIndex]);
        groupEntryIndex++;
    c2:
        if (groupEntryIndex < self->entryCount) goto b2;
        break;
    }
    case 3: {
        s32 presentationEntryId;
        s32 initialTextSequenceKind;
        u32 excludedEntryIndex;
        s32 presentationUnitAddress;
        self->currentEntryId = self->arr[self->entryIndex];
        self->savedEntryResultCode = MenuWidget_GetSavedEntryResultCode(self->currentEntryId);
        if (self->flowControlFlags.presentGroupAsOne != 0) {
            presentationEntryId = UiWindow_SelectGroupedResultEntry(self->resultGroupEntryId);
            if (presentationEntryId == 0xffff) {
                presentationEntryId = self->currentEntryId;
            }
        } else {
            presentationEntryId = self->currentEntryId;
        }
        presentationUnitAddress = UiWindow_SelectEntryResultUnit(presentationEntryId, 0);
        if (self->flowControlFlags.b0 == 0) goto z3;
        if (self->flowControlFlags.presentGroupAsOne == 0) goto nz3;
    z3:
        initialTextSequenceKind = 0;
        goto e3;
    nz3:
        if (self->entryIndex == self->entryCount - 1) {
            if (self->flowControlFlags.b1 != 0) {
                initialTextSequenceKind = 3;
            } else {
                initialTextSequenceKind = 1;
            }
        } else {
            initialTextSequenceKind = 1;
        }
    e3:
        excludedEntryIndex = 0;
        goto c3;
    b3:
        if (self->currentEntryId == gUiWindowEntryResultInitialTextExcludedEntryIds[excludedEntryIndex]) goto d3;
        excludedEntryIndex++;
    c3:
        if (excludedEntryIndex < 1) goto b3;
    d3:
        if (excludedEntryIndex < 1) {
            self->segmentedTextSequenceHost = 0;
            break;
        }
        self->segmentedTextSequenceHost = UiWindow_CreateSegmentedTextSequenceHost(initialTextSequenceKind, &self->resultGroupEntryId, presentationUnitAddress);
        break;
    }
    case 5:
        self->entryResultsListWindow = UiWindow_CreateEntryResultsList(self->resultGroupEntryId, 0, ResourceLoad_GetFilePayloadByKey(self->resourceLoadRequest, gUiWindowInitialEntryResultsLayoutKeyStorage));
        break;
    case 7:
        self->descriptorVariantFlags.useVariantOneDescriptors = 1;
        self->selectedResultUnitAddress = 0;
        *(u32 *)&self->flowControlFlags &= ~8;
        if (UiWindow_BuildEntryResultGroupSelection(self, 1) != 0) {
            MenuWidget_ApplyEntryGroupStateSaveOperationsThunk(self->resultGroupEntryId);
        }
        break;
    case 8:
        self->segmentedTextSequenceHost = UiWindow_CreateSegmentedTextSequenceHost(4, &self->resultGroupEntryId, 0);
        self->stateDelayCount = 10;
        break;
    case 9:
        self->currentEntryId = self->arr[self->entryIndex];
        self->savedEntryResultCode = MenuWidget_GetSavedEntryResultCode(self->currentEntryId);
        self->selectedResultUnitAddress = UiWindow_SelectEntryResultUnit(self->currentEntryId, 1);
        self->segmentedTextSequenceHost = UiWindow_CreateSegmentedTextSequenceHost(1, &self->resultGroupEntryId, self->selectedResultUnitAddress);
        break;
    case 10: {
        u16 entryId = self->arr[self->entryIndex];
        UiEntryResultDefinitionView *entryDefinition = SystemData_GetMenuEntryDefinition(entryId);
        u16 *entryResourceRecord = SystemData_GetEntryResourceRecord(entryId);
        s32 baseGrowthGain = entryDefinition->baseGrowthGain;
        s32 layoutDataAddress = ResourceLoad_GetFilePayloadByKey(self->resourceLoadRequest, gUiWindowEntryResultGrowthLayoutKeyStorage);
        self->unitGrowthResultsWindow = UiWindow_CreateEntryUnitGrowthResultsWindow(entryId, *entryResourceRecord, 0, baseGrowthGain, 1, layoutDataAddress);
        break;
    }
    case 12:
        self->segmentedTextSequenceHost = UiWindow_CreateSegmentedTextSequenceHost(2, &self->resultGroupEntryId, self->selectedResultUnitAddress);
        break;
    case 13:
        self->entryResultsListWindow = UiWindow_CreateEntryResultsList(self->resultGroupEntryId, 1, ResourceLoad_GetFilePayloadByKey(self->resourceLoadRequest, gUiWindowFinalEntryResultsLayoutKeyStorage));
        break;
    case 14:
        if (SystemData_GetMenuEntryDefinition(self->resultGroupEntryId)->resultMessageOffset != 0) {
            *(u32 *)&self->flowControlFlags |= 8;
            self->stateDelayCount = 10;
        }
        break;
    case 15:
        self->segmentedTextSequenceHost = UiWindow_CreateSegmentedTextSequenceHost(6, &self->resultGroupEntryId, 0);
        break;
    case 17:
        self->entryCount = MenuWidget_CollectFilteredEntryIdsThunk(0x200, &self->resultGroupEntryId, 1);
        break;
    case 18:
        self->segmentedTextSequenceHost = UiWindow_CreateSegmentedTextSequenceHost(5, &self->resultGroupEntryId, 0);
        MenuWidget_ApplyEntryGroupResultCountdown(self->resultGroupEntryId);
        break;
    case 20:
        break;
    }
    self->flowState = requestedState;
}
