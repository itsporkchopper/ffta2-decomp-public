#include "types.h"

typedef struct { u32 nodeResourcePathFormatAddress; u32 entryResourcePathFormatAddress; u8 textEntryCount; u8 pad9; u16 messageId; u16 nodeId; u8 pade[0xe]; void *requestOwner; } UiEntryTitleDisplayRequestParametersView;
typedef struct { u8 requestSlotIndex; void *createRequestCallback; s32 inlineCreationParameterWord; u16 drawPriorityOffset; u8 displayControlByte; u8 bf; UiEntryTitleDisplayRequestParametersView *requestCreationData; } UiEntryTitleCreateRequestCommandView;
typedef struct {
    u8 pad[0xb4];
    s32 sceneResourceEntryId;
    u8 pad2[0xc0];
    UiEntryTitleCreateRequestCommandView resourceRequestCommand;
    UiEntryTitleDisplayRequestParametersView displayRequestParameters;
} UiEntryTitleSequenceWindowView;
typedef struct { u32 f0; u32 f4; u32 nodeResourcePathFormatAddress; u32 entryResourcePathFormatAddress; } UiEntryTitleResourceFormatsPrefixView;
extern UiEntryTitleResourceFormatsPrefixView gUiWindowSharedTextChoiceAndSequenceStorage;
extern void MI_CpuFill8(void *, s32, s32);
extern void UiSequence_SetCommandBuffer(UiEntryTitleSequenceWindowView *, void *, s32);
extern void UiSequence_AppendCommand(UiEntryTitleSequenceWindowView *, s32, void *);
extern void UiObj_SetRect(UiEntryTitleSequenceWindowView *, s32, s32, s32, s32);
extern void UiObj_ShowTree(UiEntryTitleSequenceWindowView *);
extern void UiWindow_CreateAndOpenResourceRequestDisplay(void);

void UiWindow_BuildEntryTitleSequence(UiEntryTitleSequenceWindowView *sequenceWindow)
{
    UiEntryTitleDisplayRequestParametersView *displayRequestParameters = &sequenceWindow->displayRequestParameters;
    UiEntryTitleCreateRequestCommandView *createRequestCommand;
    MI_CpuFill8(displayRequestParameters, 0, 0x20);
    displayRequestParameters->nodeResourcePathFormatAddress = gUiWindowSharedTextChoiceAndSequenceStorage.nodeResourcePathFormatAddress;
    displayRequestParameters->entryResourcePathFormatAddress = gUiWindowSharedTextChoiceAndSequenceStorage.entryResourcePathFormatAddress;
    displayRequestParameters->textEntryCount = 1;
    displayRequestParameters->messageId = sequenceWindow->sceneResourceEntryId + 0x1770;
    displayRequestParameters->nodeId = 0x1b;
    displayRequestParameters->requestOwner = sequenceWindow;
    sequenceWindow->resourceRequestCommand.requestSlotIndex = 0;
    createRequestCommand = &sequenceWindow->resourceRequestCommand;
    createRequestCommand->createRequestCallback = UiWindow_CreateAndOpenResourceRequestDisplay;
    createRequestCommand->inlineCreationParameterWord = 0;
    createRequestCommand->drawPriorityOffset = 0;
    createRequestCommand->displayControlByte = 0x20;
    createRequestCommand->bf = 0;
    createRequestCommand->requestCreationData = displayRequestParameters;
    UiSequence_SetCommandBuffer(sequenceWindow, (u8 *)sequenceWindow + 0xb8, 0x18);
    UiSequence_AppendCommand(sequenceWindow, 0xb, &sequenceWindow->resourceRequestCommand);
    UiSequence_AppendCommand(sequenceWindow, 0xd, 0);
    UiSequence_AppendCommand(sequenceWindow, 0xa, 0);
    UiObj_SetRect(sequenceWindow, 0, 0, 0x100, 0xc0);
    UiObj_ShowTree(sequenceWindow);
}
