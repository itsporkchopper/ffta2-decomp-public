#include "types.h"

typedef struct {
    u32 firstResourcePathFormat;
    u32 secondResourcePathFormat;
    u8 pad[0x1c - 8];
    void *requestOwner;
} UiTimedBattleStartDisplayRequestParametersView;

typedef struct {
    u8 requestSlotIndex;
    void *createRequestCallback;
    u32 inlineCreationParameterWord;
    u16 drawPriorityOffset;
    u8 be;
    u8 bf;
    UiTimedBattleStartDisplayRequestParametersView *requestParameters;
} UiTimedBattleStartCreateRequestCommandView;

typedef struct {
    u8 pad[0x170];
    UiTimedBattleStartCreateRequestCommandView createRequestCommand;
    UiTimedBattleStartDisplayRequestParametersView displayRequestParameters;
} UiTimedBattleStartSequencePrefixView;

extern u32 gUiWindowSharedTextChoiceAndSequenceStorage[];
extern void UiWindow_CreateAndOpenResourceRequestDisplay();
extern void MI_CpuFill8(void *destination, s32 fillValue, s32 byteCount);
extern void UiSequence_SetCommandBuffer(void *sequenceObject, void *commandBuffer, s32 commandCapacity);
extern void UiSequence_AppendCommand(void *sequenceObject, s32 commandType, u32 operand);
extern void UiObj_SetRect(void *object, u16 x, u16 y, s32 width, u16 height);
extern void UiObj_ShowTree(void *treeCursor);

void UiWindow_BuildTimedBattleStartSequence(UiTimedBattleStartSequencePrefixView *sequenceWindow)
{
    UiTimedBattleStartDisplayRequestParametersView *displayRequestParameters = &sequenceWindow->displayRequestParameters;
    UiTimedBattleStartCreateRequestCommandView *createRequestCommand;

    MI_CpuFill8(displayRequestParameters, 0, 0x20);
    displayRequestParameters->firstResourcePathFormat = gUiWindowSharedTextChoiceAndSequenceStorage[8];
    displayRequestParameters->secondResourcePathFormat = gUiWindowSharedTextChoiceAndSequenceStorage[9];
    displayRequestParameters->requestOwner = sequenceWindow;
    createRequestCommand = &sequenceWindow->createRequestCommand;
    createRequestCommand->requestSlotIndex = 0;
    createRequestCommand->createRequestCallback = UiWindow_CreateAndOpenResourceRequestDisplay;
    createRequestCommand->inlineCreationParameterWord = 0;
    createRequestCommand->drawPriorityOffset = 0;
    createRequestCommand->be = 0x20;
    createRequestCommand->bf = 0;
    createRequestCommand->requestParameters = displayRequestParameters;
    UiSequence_SetCommandBuffer(sequenceWindow, (u8 *)sequenceWindow + 0xb0, 0x18);
    UiSequence_AppendCommand(sequenceWindow, 0xb, (u32)&sequenceWindow->createRequestCommand);
    UiSequence_AppendCommand(sequenceWindow, 0xe, 0x30000);
    UiSequence_AppendCommand(sequenceWindow, 5, 0x60);
    UiSequence_AppendCommand(sequenceWindow, 0x16, 0x20014);
    UiSequence_AppendCommand(sequenceWindow, 5, 0x72);
    UiSequence_AppendCommand(sequenceWindow, 0x16, 0x20015);
    UiSequence_AppendCommand(sequenceWindow, 5, 0x1e);
    UiSequence_AppendCommand(sequenceWindow, 0xd, 0);
    UiObj_SetRect(sequenceWindow, 0, 0, 0x100, 0xc0);
    UiObj_ShowTree(sequenceWindow);
}
