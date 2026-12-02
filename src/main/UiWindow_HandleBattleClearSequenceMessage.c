#include "types.h"

typedef struct {
    u8 layoutResourceType;
    u8 layoutAllocationHeapId;
    u16 pad2;
    const void *layoutResourceName;
    u8 midiResourceType;
    u8 midiAllocationHeapId;
    u16 padA;
    u32 midiEntryId;
} UiBattleClearLoadDescriptorPair;

typedef struct {
    u8 pad[0xac];
    s32 streamFadeOutPending : 1;
    s32 streamDrainPending : 1;
    s32 rest : 30;
    void *resourceLoadRequest;
    u32 displayVariantIndex;
    u8 padb8[0x190 - 0xb8];
    UiBattleClearLoadDescriptorPair loadDescriptors;
} O;

typedef struct {
    u32 messageId;
    void *sequenceArguments;
} Msg;

typedef struct { u32 pad[12]; void *battleClearSequenceWindow; } UiBattleClearSequenceRegistryView;

extern UiBattleClearSequenceRegistryView gUiWindows;
extern const u8 gUiWindowBattleClearLoadKeyStorage[];

extern void UiWindow_ResetRequestState(void *requestWindow);
extern void MI_CpuCopy8(void *src, void *dst, s32 n);
extern void *ResourceLoad_Start(void *descriptorAddress, s32 descriptorCount, void *receiver);
extern void ResourceLoad_RequestDestroy(void *loadGroup);
extern s32 EventAudio_IsStreamActive(void);
extern void AudioStream_FadeVolumePercent(s32 stepCount, s32 targetPercent);
extern void UiWindow_BuildBattleClearSequence(void *sequenceWindow);
extern s32 AudioStream_GetVolumePercent(void);
extern void AudioStream_RequestDrain(void);
extern s32 AudioStream_IsDrainComplete(void);
extern void AudioStream_Stop(void);
extern void UiSequence_ProcessCommands(void *sequenceObject);
extern void Battle_ResetMarkedRosterUnitState(void);
extern u32 Stub_ReturnZero(void *o, s32 v);

u32 UiWindow_HandleBattleClearSequenceMessage(O *object, Msg *message)
{
    switch (message->messageId) {
    case 1:
        UiWindow_ResetRequestState(object);
        MI_CpuCopy8(message->sequenceArguments, &object->displayVariantIndex, 8);
        object->loadDescriptors.layoutResourceType = 1;
        object->loadDescriptors.layoutAllocationHeapId = 0xff;
        object->loadDescriptors.layoutResourceName = gUiWindowBattleClearLoadKeyStorage;
        {
            u32 midiEntryId;
            if (object->displayVariantIndex == 0) midiEntryId = 0x31; else midiEntryId = 0x32;
            object->loadDescriptors.midiResourceType = 8;
            object->loadDescriptors.midiAllocationHeapId = 0xff;
            object->loadDescriptors.midiEntryId = midiEntryId;
        }
        object->resourceLoadRequest = ResourceLoad_Start(&object->loadDescriptors, 2, object);
        object->streamFadeOutPending = 0;
        object->streamDrainPending = 0;
        if (EventAudio_IsStreamActive() != 0) {
            AudioStream_FadeVolumePercent(0x1e, 0);
            object->streamFadeOutPending = -1;
        }
        gUiWindows.battleClearSequenceWindow = object;
        break;
    case 7:
        UiWindow_BuildBattleClearSequence(object);
        break;
    case 8:
        if (object->streamFadeOutPending != 0) {
            if (AudioStream_GetVolumePercent() != 0) break;
            object->streamFadeOutPending = 0;
            AudioStream_RequestDrain();
            object->streamDrainPending = -1;
        }
        if (object->streamDrainPending != 0) {
            if (AudioStream_IsDrainComplete() == 0) break;
            AudioStream_Stop();
            object->streamDrainPending = 0;
        }
        UiSequence_ProcessCommands(object);
        break;
    case 2:
        if (object->resourceLoadRequest != 0) {
            ResourceLoad_RequestDestroy(object->resourceLoadRequest);
            object->resourceLoadRequest = 0;
        }
        if (object->displayVariantIndex == 1) {
            Battle_ResetMarkedRosterUnitState();
        }
        gUiWindows.battleClearSequenceWindow = 0;
        break;
    default:
        return Stub_ReturnZero(object, 0);
    }
    return 0;
}
