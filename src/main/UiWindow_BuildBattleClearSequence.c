#include "types.h"

typedef struct {
    u8 requestSlotIndex;
    void *createRequestCallback;
    u32 inlineCreationParameterWord;
    u16 drawPriorityOffset;
    u8 relativePolygonIdOverride;
    u8 requestKind;
    void *requestCreationData;
} UiBattleClearCreateRequestCommandView;

typedef struct {
    u8 padx[0xb0];
    void *resourceLoadGroup;
    u32 displayVariantIndex;
    u8 padb8[0x17c - 0xb8];
    UiBattleClearCreateRequestCommandView childRequestCommand;
    u8 pad190[0x1a0 - 0x190];
    u32 soundPlayer;
    u16 targetVolumePercent;
    u16 fadeStepCount;
} UiBattleClearSequenceWindowView;

extern const u8 gUiWindowBattleClearPayloadKeyStorage[];
extern void UiWindow_CreateBattleClearSequenceChild(void *creationArguments);

extern u32 ResourceLoad_GetFilePayloadByKey(void *loadGroup, const void *resourceKey);
extern void UiSequence_SetCommandBuffer(void *sequenceObject, void *commandBuffer, s32 commandCapacity);
extern void UiSequence_AppendCommand(void *sequenceObject, s32 commandType, u32 operand);
extern u32 ResourceLoad_GetPayloadByIndex(void *resourceLoadObject, s32 payloadIndex);
extern void UiObj_SetRect(void *object, u16 x, u16 y, s32 width, u16 height);
extern void UiObj_ShowTree(void *treeCursor);

void UiWindow_BuildBattleClearSequence(UiBattleClearSequenceWindowView *sequenceWindow)
{
    u32 waitStepCount;
    u32 soundPlayer;

    {
    u32 layoutResource = ResourceLoad_GetFilePayloadByKey(sequenceWindow->resourceLoadGroup, gUiWindowBattleClearPayloadKeyStorage);
    UiBattleClearCreateRequestCommandView *childRequestCommand = &sequenceWindow->childRequestCommand;
    sequenceWindow->childRequestCommand.requestSlotIndex = 0;
    childRequestCommand->createRequestCallback = UiWindow_CreateBattleClearSequenceChild;
    childRequestCommand->inlineCreationParameterWord = layoutResource;
    childRequestCommand->drawPriorityOffset = 0;
    childRequestCommand->relativePolygonIdOverride = 0;
    childRequestCommand->requestKind = 0;
    childRequestCommand->requestCreationData = &sequenceWindow->displayVariantIndex;
    }
    UiSequence_SetCommandBuffer(sequenceWindow, (u8 *)sequenceWindow + 0xbc, 0x18);
    if (sequenceWindow->displayVariantIndex == 0) {
        waitStepCount = 0x5a;
    } else {
        waitStepCount = 0x3c;
    }
    soundPlayer = ResourceLoad_GetPayloadByIndex(sequenceWindow->resourceLoadGroup, 1);
    sequenceWindow->soundPlayer = soundPlayer;
    sequenceWindow->targetVolumePercent = 0;
    sequenceWindow->fadeStepCount = 0x1e;
    UiSequence_AppendCommand(sequenceWindow, 0xb, (u32)&sequenceWindow->childRequestCommand);
    UiSequence_AppendCommand(sequenceWindow, 0x15, soundPlayer);
    UiSequence_AppendCommand(sequenceWindow, 5, waitStepCount);
    UiSequence_AppendCommand(sequenceWindow, 6, 3);
    UiSequence_AppendCommand(sequenceWindow, 0x17, (u32)&sequenceWindow->soundPlayer);
    UiSequence_AppendCommand(sequenceWindow, 0xc, 0);
    UiSequence_AppendCommand(sequenceWindow, 0xd, 0);
    UiSequence_AppendCommand(sequenceWindow, 0xa, 0);
    UiObj_SetRect(sequenceWindow, 0, 0, 0x100, 0xc0);
    UiObj_ShowTree(sequenceWindow);
}
