#include "resource_load_descriptor.h"
#include "entry_data.h"
#include "save_data.h"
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

typedef struct {
    s32 b0 : 1;
    s32 audioFadePending : 1;
    s32 audioDrainPending : 1;
    s32 b3 : 1;
    s32 itemRewardsPending : 1;
} UiWindowEntryGrowthFlags;

typedef struct {
    u32 b0 : 1;
} UiWindowEntryGrowthUnsignedFlag;

typedef struct {
    u8 pad[0x7c];
    u8 flowState;
    u8 stateDelayCount;
    u16 entryId;
    u8 resultCode;
    u8 baseGrowthGain;
    u16 pad82;
    UiWindowEntryGrowthFlags flowControlFlags;
    s32 unitGrowthResultsWindow;
    s32 itemRewardListWindow;
    s32 resourceLoadRequest;
} UiWindowEntryGrowthWindowView;

typedef struct {
    u8 flowMode;
    u8 pad01[3];
    EntryResultSequenceWindowView *sequenceObject;
    UiWindowEntryGrowthWindowView *growthFlowObject;
} UiWindowEntryResultFlowState;

typedef struct {
    u32 pad[3];
    void (*yieldCallback)(s32);
} UiWindowYieldTaskView;

typedef struct { u16 entryId; u8 resultCode; u8 baseGrowthGain; u32 f4; void *payload; u32 fc; } UiWindowEntryGrowthCreateMessage;

typedef struct {
    u16 entryId;
    u8 resultCode;
    u8 baseGrowthGain;
} UiWindowEntryGrowthMessagePayload;

typedef struct {
    s32 code;
    UiWindowEntryGrowthMessagePayload *p;
} UiWindowEntryGrowthMessage;

/* The 12-byte flow state (mode byte, sequence object, growth object) is declared
   as its first byte: as a struct-typed global it moves the mode load in
   UiWindow_CreateEntryUnitGrowthResultsFlowIfAbsent above the stack store. */
extern u8 gUiWindowEntryUnitGrowthResultsFlowMode;
#define UI_WINDOW_ENTRY_RESULT_FLOW_STATE ((UiWindowEntryResultFlowState *)&gUiWindowEntryUnitGrowthResultsFlowMode)

extern u8 gUiWindowEntryResultSequenceLayoutLoadKeyStorage[];
extern void UiObj_SetRect(void *object, s32, s32, s32, s32);
extern void UiObj_ShowTree(void *object);
extern void UiObj_RequestDestroy(void *object);
extern void ResourceLoad_RequestDestroy(s32);
extern void UiWindow_EnterEntryResultFlowState(EntryResultSequenceWindowView *, s32);
extern s32 UiWindow_ProcessEntryResultFlowState(EntryResultSequenceWindowView *);
extern s32 Stub_ReturnZero(void *object, s32);
extern const char gUiWindowEntryGrowthLayoutKeyStorage[];
extern const char gUiWindowEntryItemRewardsLayoutKeyStorage[];
extern s32 ResourceLoad_GetFilePayloadByKey(s32, const char *);
extern s32 UiWindow_CreateEntryUnitGrowthResultsWindow(u16, s32, s32, s32, s32, s32);
extern SaveSecondaryBlock *SaveData_GetSecondaryBlockThunk(void);
extern void MenuWidget_AdjustItemRewardCount(s32);
extern s32 MenuWidget_GetItemRewardCount(void);
extern s32 UiWindow_CreateItemRewardList(s32);
extern s32 AudioStream_GetVolumePercent(void);
extern void AudioStream_RequestDrain(void);
extern s32 AudioStream_IsDrainComplete(void);
extern void AudioStream_Stop(void);
extern s32 UiObj_DestroyIfClosed(s32);
extern u8 gUiWindowEntryGrowthAndRewardsLayoutLoadKeyStorage[];
extern s32 ResourceLoad_GetEntryDataHeader(void);
extern s32 EventAudio_IsStreamActive(void);
extern void AudioStream_FadeVolumePercent(s32, s32);
extern s32 MenuWidget_GetEntryGroupResultProcessingPendingFlag(void);
extern s32 MenuWidget_CollectFilteredEntryIdsThunk(s32, u16 *, s32);
extern void MenuWidget_MarkRepresentativeEntryGroupFlaggedIfSummaryState2Or3(u16);
extern void MenuWidget_ApplyEntryGroupResultCountdown(u16);
extern void SaveData_UpdateFlaggedEntryCount(void);
extern void MenuWidget_ClearEntryGroupResultProcessingPendingFlag(void);
extern s32 MenuWidget_GetStateFourEntryResultFlag(void);
extern s32 MenuWidget_GetPendingEntryResultValuesFlag(void);
extern void MenuWidget_RefreshAllEntryConditionStates(void);
extern void UiObj_Create(s32, s32, void *, void *);
extern void MenuWidget_ClearPendingEntryResultValuesFlag(void);
extern void MenuWidget_ClearStateFourEntryResultFlag(void);

s32 UiWindow_PreparePendingEntryResultFlags(void);

const ResourceLoadDescriptor gUiWindowEntryResultSequenceLoadDescriptors[17] = {
    { 1, 255, { 0, 0 }, (u32)gUiWindowEntryResultSequenceLayoutLoadKeyStorage },
    { 3, 6, { 0, 0 }, 0x11 },
    { 3, 6, { 0, 0 }, 0x2d },
    { 3, 6, { 0, 0 }, 0x6 },
    { 3, 6, { 0, 0 }, 0x0 },
    { 3, 6, { 0, 0 }, 0x5 },
    { 3, 6, { 0, 0 }, 0xb },
    { 3, 6, { 0, 0 }, 0x31 },
    { 4, 6, { 0, 0 }, 0xb },
    { 4, 6, { 0, 0 }, 0x2 },
    { 4, 6, { 0, 0 }, 0x3 },
    { 4, 6, { 0, 0 }, 0xa },
    { 9, 255, { 0, 0 }, 0x4 },
    { 10, 5, { 0, 0 }, 0x0 },
    { 10, 5, { 0, 0 }, 0x10000 },
    { 10, 5, { 0, 0 }, 0x20000 },
    { 10, 5, { 0, 0 }, 0x1 },
};


s32 UiWindow_HandleEntryResultSequenceMessage(EntryResultSequenceWindowView *self, EntryResultSequenceMessagePrefixView *message)
{
    switch (message->messageId) {
    case 1:
        self->stateDelayCount = 0;
        self->flowControlFlags = 0;
        self->segmentedTextSequenceHost = 0;
        self->entryResultsListWindow = 0;
        self->unitGrowthResultsWindow = 0;
        self->resourceLoadRequest = ResourceLoad_Start((u32)gUiWindowEntryResultSequenceLoadDescriptors, 0x11, (u32)self);
        self->flowState = 1;
        UiObj_SetRect(self, 0, 0, 0x100, 0xc0);
        UI_WINDOW_ENTRY_RESULT_FLOW_STATE->sequenceObject = self;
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
        UI_WINDOW_ENTRY_RESULT_FLOW_STATE->sequenceObject = 0;
        break;
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}

void UiWindow_EnterEntryGrowthAndItemRewardsState(UiWindowEntryGrowthWindowView *self, s32 newFlowState)
{
    if (self->flowState == newFlowState) {
        return;
    }
    switch (newFlowState) {
    case 2: {
        s32 layoutData;
        s32 optionalEntryResourceKey = 0;
        layoutData = ResourceLoad_GetFilePayloadByKey(self->resourceLoadRequest, gUiWindowEntryGrowthLayoutKeyStorage);
        if (self->flowControlFlags.b3 != 0) {
            optionalEntryResourceKey = SystemData_GetEntryResourceRecord(self->entryId)->resourceId;
        }
        self->unitGrowthResultsWindow = UiWindow_CreateEntryUnitGrowthResultsWindow(self->entryId, optionalEntryResourceKey, self->resultCode, self->baseGrowthGain, 0, layoutData);
        break;
    }
    case 3: {
        s32 resultCodeQualifies = 0;
        *(u32 *)&self->flowControlFlags &= ~0x10;
        if (SaveData_GetSecondaryBlockThunk()->controlFlags.unitPresentationRecorded != 0) {
            break;
        }
        switch (self->resultCode) {
        case 2:
        case 3:
            resultCodeQualifies = 1;
            break;
        }
        if (resultCodeQualifies == 0) {
            break;
        }
        MenuWidget_AdjustItemRewardCount(1);
        if (MenuWidget_GetItemRewardCount() == 0) {
            break;
        }
        *(u32 *)&self->flowControlFlags |= 0x10;
        self->stateDelayCount = 10;
        break;
    }
    case 4:
        self->itemRewardListWindow = UiWindow_CreateItemRewardList(ResourceLoad_GetFilePayloadByKey(self->resourceLoadRequest, gUiWindowEntryItemRewardsLayoutKeyStorage));
        break;
    case 5:
        UiObj_RequestDestroy(self);
        break;
    }
    self->flowState = newFlowState;
}

s32 UiWindow_ProcessEntryGrowthAndItemRewardsState(UiWindowEntryGrowthWindowView *self)
{
    switch (self->flowState) {
    case 1:
        if (self->flowControlFlags.audioFadePending != 0) {
            if (AudioStream_GetVolumePercent() != 0) {
                break;
            }
            *(u32 *)&self->flowControlFlags &= ~2;
            AudioStream_RequestDrain();
            *(u32 *)&self->flowControlFlags |= 4;
        }
        if (self->flowControlFlags.audioDrainPending != 0) {
            if (AudioStream_IsDrainComplete() == 0) {
                break;
            }
            AudioStream_Stop();
            *(u32 *)&self->flowControlFlags &= ~4;
        }
        if (self->flowControlFlags.audioFadePending != 0) {
            break;
        }
        if (self->flowControlFlags.audioDrainPending != 0) {
            break;
        }
        return 2;
    case 2:
        self->unitGrowthResultsWindow = UiObj_DestroyIfClosed(self->unitGrowthResultsWindow);
        if (self->unitGrowthResultsWindow != 0) {
            break;
        }
        return 3;
    case 3:
        if (self->flowControlFlags.itemRewardsPending == 0) {
            return 5;
        }
        if (self->stateDelayCount != 0) {
            self->stateDelayCount--;
        }
        if (self->stateDelayCount != 0) {
            break;
        }
        return 4;
    case 4:
        self->itemRewardListWindow = UiObj_DestroyIfClosed(self->itemRewardListWindow);
        if (self->itemRewardListWindow != 0) {
            break;
        }
        return 5;
    case 5:
        return 0x14;
    case 0:
    case 6:
        break;
    }
    return 0;
}

const ResourceLoadDescriptor gUiWindowEntryGrowthAndRewardsLoadDescriptors[4] = {
    { 1, 255, { 0, 0 }, (u32)gUiWindowEntryGrowthAndRewardsLayoutLoadKeyStorage },
    { 3, 6, { 0, 0 }, 0x0 },
    { 10, 5, { 0, 0 }, 0x1 },
    { 4, 255, { 0, 0 }, 0xa },
};


s32 UiWindow_HandleEntryGrowthAndItemRewardsMessage(UiWindowEntryGrowthWindowView *self, UiWindowEntryGrowthMessage *message)
{
    switch (message->code) {
    case 1: {
        UiWindowEntryGrowthMessagePayload *messagePayload = message->p;
        s32 r5;
        self->flowState = 0;
        self->entryId = messagePayload->entryId;
        r5 = 3;
        self->resultCode = messagePayload->resultCode;
        self->baseGrowthGain = messagePayload->baseGrowthGain;
        *(u32 *)&self->flowControlFlags = 0;
        self->unitGrowthResultsWindow = 0;
        if (ResourceLoad_GetEntryDataHeader() == 0) {
            if (SystemData_GetTable(SYSTEM_DATA_ENTRY_RESOURCE) == 0) {
                r5 = 4;
            }
        }
        self->resourceLoadRequest = ResourceLoad_Start((u32)gUiWindowEntryGrowthAndRewardsLoadDescriptors, r5, (u32)self);
        UiObj_SetRect(self, 0, 0, 0x100, 0xc0);
        if (EventAudio_IsStreamActive() != 0) {
            AudioStream_FadeVolumePercent(0x1e, 0);
            *(u32 *)&self->flowControlFlags |= 2;
        }
        UI_WINDOW_ENTRY_RESULT_FLOW_STATE->growthFlowObject = self;
        break;
    }
    case 7:
        UiObj_ShowTree(self);
        break;
    case 5:
        ((UiWindowEntryGrowthUnsignedFlag *)&self->flowControlFlags)->b0 = 1;
        UiWindow_EnterEntryGrowthAndItemRewardsState(self, 1);
        break;
    case 8:
        if (self->flowControlFlags.b0 != 0) {
            s32 nextFlowState = UiWindow_ProcessEntryGrowthAndItemRewardsState(self);
            if (nextFlowState != 0) {
                UiWindow_EnterEntryGrowthAndItemRewardsState(self, nextFlowState);
            }
        }
        break;
    case 2:
        if (self->resourceLoadRequest != 0) {
            ResourceLoad_RequestDestroy(self->resourceLoadRequest);
            self->resourceLoadRequest = 0;
        }
        UI_WINDOW_ENTRY_RESULT_FLOW_STATE->growthFlowObject = 0;
        break;
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}

BOOL UiWindow_PreparePendingEntryResults(void)
{
    BOOL resultsPending = 0;
    if (UiWindow_PreparePendingEntryResultFlags() != 0) {
        resultsPending = 1;
    }
    return resultsPending;
}

#pragma opt_loop_invariants off
s32 UiWindow_PreparePendingEntryResultFlags(void)
{
    u16 entryIds[16];
    s32 groupResultsProcessed = 0;
    s32 entryIdCount;
    s32 i;
    s32 resultFlags;
    if (MenuWidget_GetEntryGroupResultProcessingPendingFlag() != 0) {
        for (;;) {
            entryIdCount = MenuWidget_CollectFilteredEntryIdsThunk(0x8019c00, entryIds, 0x10);
            if (entryIdCount == 0) {
                break;
            }
            i = groupResultsProcessed;
            goto cond;
        body:
            MenuWidget_MarkRepresentativeEntryGroupFlaggedIfSummaryState2Or3(entryIds[i]);
            MenuWidget_ApplyEntryGroupResultCountdown(entryIds[i]);
            i++;
        cond:
            if ((u32)i < (u32)entryIdCount) goto body;
        }
        SaveData_UpdateFlaggedEntryCount();
        MenuWidget_ClearEntryGroupResultProcessingPendingFlag();
        groupResultsProcessed = 1;
    }
    resultFlags = 0;
    if (MenuWidget_GetStateFourEntryResultFlag() != 0) {
        resultFlags |= 2;
    }
    if (MenuWidget_GetPendingEntryResultValuesFlag() != 0) {
        resultFlags |= 1;
    }
    if (groupResultsProcessed != 0) {
        if (resultFlags == 0) {
            MenuWidget_RefreshAllEntryConditionStates();
        }
    }
    return resultFlags;
}
#pragma opt_loop_invariants reset

BOOL UiWindow_RunEntryResultSequenceAndWait(UiWindowYieldTaskView *task)
{
    if (UiWindow_PreparePendingEntryResults() == 0) {
        return 0;
    }
    UiObj_Create(0, 0xb8, (void *)UiWindow_HandleEntryResultSequenceMessage, 0);
w:
    if (UI_WINDOW_ENTRY_RESULT_FLOW_STATE->sequenceObject != 0) {
        task->yieldCallback(1);
        goto w;
    }
    MenuWidget_ClearPendingEntryResultValuesFlag();
    MenuWidget_ClearStateFourEntryResultFlag();
    MenuWidget_RefreshAllEntryConditionStates();
    return 1;
}

void UiWindow_SetEntryUnitGrowthResultsFlowMode(s32 a, s32 b)
{
    u8 flowMode;
    if (b != 0) {
        flowMode = 2;
    } else {
        flowMode = 4;
    }
    gUiWindowEntryUnitGrowthResultsFlowMode = flowMode;
}

void UiWindow_CreateEntryUnitGrowthResultsFlowIfAbsent(u16 entryId, SaveSceneEntryParameters *sceneEntryParameters)
{
    UiWindowEntryGrowthCreateMessage createMessage;
    u32 baseGrowthGain;
    if (UI_WINDOW_ENTRY_RESULT_FLOW_STATE->growthFlowObject != 0) return;
    createMessage.entryId = entryId;
    createMessage.resultCode = gUiWindowEntryUnitGrowthResultsFlowMode;
    baseGrowthGain = sceneEntryParameters->baseGrowthGain;
    if (baseGrowthGain > 0x63) baseGrowthGain = 0x63;
    createMessage.baseGrowthGain = baseGrowthGain;
    createMessage.payload = &createMessage;
    gUiWindowEntryUnitGrowthResultsFlowMode = 0;
    UiObj_Create(0, 0x94, (void *)UiWindow_HandleEntryGrowthAndItemRewardsMessage, &createMessage.f4);
}

BOOL UiWindow_IsEntryUnitGrowthResultsFlowAbsent(void)
{
    switch ((u32)UI_WINDOW_ENTRY_RESULT_FLOW_STATE->growthFlowObject) {
    default:
        return 0;
    case 0:
        return 1;
    }
}
