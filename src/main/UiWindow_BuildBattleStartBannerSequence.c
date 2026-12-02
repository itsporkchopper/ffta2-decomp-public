#include "types.h"

typedef struct { u32 nodeResourcePathFormatAddress; u32 entryResourcePathFormatAddress; u8 textEntryCount; u8 pad9; u16 messageId; u16 nodeId; u8 pade[0xe]; void *requestOwner; } UiBattleStartDisplayRequestParametersView;
typedef struct { u8 requestSlotIndex; void *createRequestCallback; s32 inlineCreationParameterWord; u16 drawPriorityOffset; u8 displayControlByte; u8 bf; UiBattleStartDisplayRequestParametersView *requestParameters; } UiBattleStartCreateRequestCommandView;
typedef struct {
    u8 pad[0xb4];
    u8 pad2[0xc8];
    UiBattleStartCreateRequestCommandView resourceRequestCommand;
    UiBattleStartDisplayRequestParametersView displayRequestParameters;
    s32 loopRequestSlotIndex;
    s32 loopStartBits;
    s32 loopEndBits;
    u8 transitionSelector;
    u8 pad3;
    u16 transitionArgument;
} UiBattleStartBannerSequenceWindowView;
typedef struct { u32 f0; u32 f4; u32 f8; u32 fc; u32 nodeResourcePathFormatAddress; u32 entryResourcePathFormatAddress; } UiBattleStartBannerResourceFormatsPrefixView;
extern UiBattleStartBannerResourceFormatsPrefixView gUiWindowSharedTextChoiceAndSequenceStorage;
extern void MI_CpuFill8(void *, s32, s32);
extern void UiSequence_SetCommandBuffer(UiBattleStartBannerSequenceWindowView *, void *, s32);
extern void UiSequence_AppendCommand(UiBattleStartBannerSequenceWindowView *, s32, s32);
extern void UiObj_SetRect(UiBattleStartBannerSequenceWindowView *, s32, s32, s32, s32);
extern void UiObj_ShowTree(UiBattleStartBannerSequenceWindowView *);
extern void UiWindow_CreateAndOpenResourceRequestDisplay(void);

void UiWindow_BuildBattleStartBannerSequence(UiBattleStartBannerSequenceWindowView *sequenceWindow)
{
    UiBattleStartDisplayRequestParametersView *displayRequestParameters = &sequenceWindow->displayRequestParameters;
    UiBattleStartCreateRequestCommandView *createRequestCommand;
    MI_CpuFill8(displayRequestParameters, 0, 0x20);
    createRequestCommand = &sequenceWindow->resourceRequestCommand;
    displayRequestParameters->nodeResourcePathFormatAddress = gUiWindowSharedTextChoiceAndSequenceStorage.nodeResourcePathFormatAddress;
    displayRequestParameters->entryResourcePathFormatAddress = gUiWindowSharedTextChoiceAndSequenceStorage.entryResourcePathFormatAddress;
    displayRequestParameters->textEntryCount = 1;
    displayRequestParameters->messageId = 0xfffe;
    displayRequestParameters->nodeId = 9;
    displayRequestParameters->requestOwner = sequenceWindow;
    sequenceWindow->resourceRequestCommand.requestSlotIndex = 0;
    createRequestCommand->createRequestCallback = UiWindow_CreateAndOpenResourceRequestDisplay;
    createRequestCommand->inlineCreationParameterWord = 0;
    createRequestCommand->drawPriorityOffset = 0;
    createRequestCommand->displayControlByte = 0x20;
    createRequestCommand->bf = 0;
    createRequestCommand->requestParameters = displayRequestParameters;
    sequenceWindow->loopRequestSlotIndex = 0;
    sequenceWindow->loopStartBits = 0x3f000000;
    sequenceWindow->loopEndBits = 0x3f800000;
    sequenceWindow->transitionSelector = 0;
    sequenceWindow->transitionArgument = 0xfffe;
    UiSequence_SetCommandBuffer(sequenceWindow, (u8 *)sequenceWindow + 0xbc, 0x18);
    UiSequence_AppendCommand(sequenceWindow, 0xb, (s32)&sequenceWindow->resourceRequestCommand);
    UiSequence_AppendCommand(sequenceWindow, 0xe, 0x30000);
    UiSequence_AppendCommand(sequenceWindow, 5, 0);
    UiSequence_AppendCommand(sequenceWindow, 0x16, 0x2000f);
    UiSequence_AppendCommand(sequenceWindow, 0x13, (s32)&sequenceWindow->loopRequestSlotIndex);
    UiSequence_AppendCommand(sequenceWindow, 5, 0x1e);
    UiSequence_AppendCommand(sequenceWindow, 6, 3);
    UiSequence_AppendCommand(sequenceWindow, 0x14, 0);
    UiSequence_AppendCommand(sequenceWindow, 0xd, 0);
    UiSequence_AppendCommand(sequenceWindow, 0xf, (s32)&sequenceWindow->transitionSelector);
    UiSequence_AppendCommand(sequenceWindow, 0x10, 0);
    UiObj_SetRect(sequenceWindow, 0, 0, 0x100, 0xc0);
    UiObj_ShowTree(sequenceWindow);
}
