#include "types.h"

typedef struct {
    u32 firstResourcePathFormat;
    u32 secondResourcePathFormat;
    u8 pad[0x1c - 8];
    void *requestOwner;
} UiGameOverDisplayRequestParametersView;

typedef struct {
    u8 requestSlotIndex;
    void *createRequestCallback;
    u32 inlineCreationParameterWord;
    u16 drawPriorityOffset;
    u8 displayControlByte;
    u8 bf;
    UiGameOverDisplayRequestParametersView *requestParameters;
} UiGameOverCreateRequestCommandView;

typedef struct {
    u8 pad[0x170];
    UiGameOverCreateRequestCommandView createRequestCommand;
    UiGameOverDisplayRequestParametersView displayRequestParameters;
    u8 pad1a4[0x1a4 - 0x1a4];
    u32 soundPlayerAddress;
    u16 targetVolumePercent;
    u16 fadeStepCount;
} UiGameOverSequencePrefixView;

extern u32 gUiWindowSharedTextChoiceAndSequenceStorage[];
extern void UiWindow_CreateAndOpenResourceRequestDisplay();
extern u32 EventAudio_GetPlayer(s32 playerIndex);
extern void MI_CpuFill8(void *destination, s32 fillValue, s32 byteCount);
extern void UiSequence_SetCommandBuffer(void *sequenceObject, void *commandBuffer, s32 commandCapacity);
extern void UiSequence_AppendCommand(void *sequenceObject, s32 commandType, u32 operand);
extern void UiObj_SetRect(void *object, u16 xPosition, u16 yPosition, s32 width, u16 height);
extern void UiObj_ShowTree(void *object);

void UiWindow_BuildGameOverSequence(UiGameOverSequencePrefixView *sequenceWindow)
{
    UiGameOverDisplayRequestParametersView *displayRequestParameters = &sequenceWindow->displayRequestParameters;
    UiGameOverCreateRequestCommandView *createRequestCommand;
    u32 soundPlayerAddress;

    MI_CpuFill8(displayRequestParameters, 0, 0x20);
    displayRequestParameters->firstResourcePathFormat = gUiWindowSharedTextChoiceAndSequenceStorage[0x12];
    displayRequestParameters->secondResourcePathFormat = gUiWindowSharedTextChoiceAndSequenceStorage[0x13];
    displayRequestParameters->requestOwner = sequenceWindow;
    createRequestCommand = &sequenceWindow->createRequestCommand;
    createRequestCommand->requestSlotIndex = 0;
    createRequestCommand->createRequestCallback = UiWindow_CreateAndOpenResourceRequestDisplay;
    createRequestCommand->inlineCreationParameterWord = 0;
    createRequestCommand->drawPriorityOffset = 0;
    createRequestCommand->displayControlByte = 0x20;
    createRequestCommand->bf = 0;
    createRequestCommand->requestParameters = displayRequestParameters;
    UiSequence_SetCommandBuffer(sequenceWindow, (u8 *)sequenceWindow + 0xb0, 0x18);
    soundPlayerAddress = EventAudio_GetPlayer(0);
    sequenceWindow->soundPlayerAddress = soundPlayerAddress;
    sequenceWindow->targetVolumePercent = 0;
    sequenceWindow->fadeStepCount = 0xb4;
    UiSequence_AppendCommand(sequenceWindow, 0xb, (u32)&sequenceWindow->createRequestCommand);
    UiSequence_AppendCommand(sequenceWindow, 0xe, 0x30000);
    UiSequence_AppendCommand(sequenceWindow, 0x15, soundPlayerAddress);
    UiSequence_AppendCommand(sequenceWindow, 5, 0x21c);
    UiSequence_AppendCommand(sequenceWindow, 0x11, 0);
    UiSequence_AppendCommand(sequenceWindow, 7, 0x5640003);
    UiSequence_AppendCommand(sequenceWindow, 0x12, 0);
    UiSequence_AppendCommand(sequenceWindow, 0x17, (u32)&sequenceWindow->soundPlayerAddress);
    UiSequence_AppendCommand(sequenceWindow, 5, 0x78);
    UiSequence_AppendCommand(sequenceWindow, 0x18, 0x3c0301);
    UiSequence_AppendCommand(sequenceWindow, 5, 0x3c);
    UiSequence_AppendCommand(sequenceWindow, 0xd, 0);
    UiSequence_AppendCommand(sequenceWindow, 0xa, 0);
    UiObj_SetRect(sequenceWindow, 0, 0, 0x100, 0xc0);
    UiObj_ShowTree(sequenceWindow);
}
