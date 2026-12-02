#include "ui_sequence_request.h"

typedef struct { u32 nodeResourcePathFormat; u32 entryResourcePathFormat; u8 textEntryCount; u8 pad9; u16 messageId; u16 nodeId; u8 pade[0xe]; void *requestOwner; } UiBattleStartDisplayRequestParametersView;
typedef struct { u8 requestSlotIndex; void *createRequestCallback; s32 inlineCreationParameterWord; u16 drawPriorityOffset; u8 displayControlByte; u8 bf; void *requestParameters; } UiBattleStartCreateRequestCommandView;
typedef struct {
    s32 sizeMode; s32 verticalAnchorMode; s32 transitionMode; s32 frameStyle; s16 xPlacementOperand; s16 yPlacementOperand; u8 widthOperandPixels; u8 heightPixels; u8 pad16[2];
    s32 titleSelector; s32 revealDelayMode; u32 creationControlBits; u16 messageId; u8 pad26[2]; void *callbackHostAddress; u8 pad2c[8];
} UiBattleStartMessageRequestParametersView;
typedef struct {
    u8 pad0[0xb0];
    s32 sequenceCreationMode;
    u8 pad1[4];
    s32 fb8;
    u8 pad2[0xc4];
    UiBattleStartCreateRequestCommandView resourceRequestCommand;
    UiBattleStartCreateRequestCommandView messageRequestCommand;
    UiBattleStartMessageRequestParametersView messageRequestParameters;
    UiBattleStartDisplayRequestParametersView displayRequestParameters;
    s32 loopRequestSlotIndex;
    s32 loopStartBits;
    s32 loopEndBits;
    u8 textTransitionSelector;
    u8 pad3;
    u16 textTransitionMessageId;
} UiBattleStartTextSequenceWindowView;
typedef struct { u32 f0; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; u32 nodeResourcePathFormat; u32 entryResourcePathFormat; } UiBattleStartResourceFormatsPrefixView;
extern UiBattleStartResourceFormatsPrefixView gUiWindowSharedTextChoiceAndSequenceStorage;
extern void MI_CpuFill8(void *, s32, s32);
extern void UiSequence_SetCommandBuffer(UiBattleStartTextSequenceWindowView *, void *, s32);
extern void UiSequence_AppendCommand(UiBattleStartTextSequenceWindowView *, s32, s32);
extern void UiObj_SetRect(UiBattleStartTextSequenceWindowView *, s32, s32, s32, s32);
extern void UiObj_ShowTree(UiBattleStartTextSequenceWindowView *);
extern void UiWindow_CreateAndOpenResourceRequestDisplay(void);

void UiWindow_BuildBattleStartTextSequence(UiBattleStartTextSequenceWindowView *sequenceWindow)
{
    UiBattleStartCreateRequestCommandView *createRequestCommand;
    UiBattleStartDisplayRequestParametersView *displayRequestParameters = &sequenceWindow->displayRequestParameters;
    UiBattleStartMessageRequestParametersView *messageRequestParameters;
    MI_CpuFill8(displayRequestParameters, 0, 0x20);
    displayRequestParameters->nodeResourcePathFormat = gUiWindowSharedTextChoiceAndSequenceStorage.nodeResourcePathFormat;
    displayRequestParameters->entryResourcePathFormat = gUiWindowSharedTextChoiceAndSequenceStorage.entryResourcePathFormat;
    displayRequestParameters->textEntryCount = 1;
    displayRequestParameters->textEntryCount = 1;
    displayRequestParameters->messageId = (u32)sequenceWindow->fb8 + 0x36b0u;
    displayRequestParameters->nodeId = 9;
    displayRequestParameters->requestOwner = sequenceWindow;
    sequenceWindow->resourceRequestCommand.requestSlotIndex = 0;
    createRequestCommand = &sequenceWindow->resourceRequestCommand;
    createRequestCommand->createRequestCallback = UiWindow_CreateAndOpenResourceRequestDisplay;
    createRequestCommand->inlineCreationParameterWord = 0;
    createRequestCommand->drawPriorityOffset = 0;
    createRequestCommand->displayControlByte = 0x20;
    createRequestCommand->bf = 0;
    createRequestCommand->requestParameters = displayRequestParameters;
    sequenceWindow->loopRequestSlotIndex = 0;
    sequenceWindow->loopStartBits = 0x3f000000;
    sequenceWindow->loopEndBits = 0x3f800000;
    MI_CpuFill8(&sequenceWindow->messageRequestParameters, 0, 0x34);
    sequenceWindow->messageRequestParameters.callbackHostAddress = sequenceWindow;
    messageRequestParameters = &sequenceWindow->messageRequestParameters;
    sequenceWindow->messageRequestParameters.messageId = (u32)sequenceWindow->fb8 + 0xa410u;
    MI_CpuFill8(messageRequestParameters, 0, 0x24);
    messageRequestParameters->sizeMode = 1;
    messageRequestParameters->verticalAnchorMode = 0;
    messageRequestParameters->transitionMode = 0;
    messageRequestParameters->frameStyle = 0;
    messageRequestParameters->titleSelector = 0;
    messageRequestParameters->revealDelayMode = 1;
    messageRequestParameters->creationControlBits |= 8;
    messageRequestParameters->xPlacementOperand = 0x7fff;
    messageRequestParameters->yPlacementOperand = 0x7fff;
    messageRequestParameters->verticalAnchorMode = 0;
    messageRequestParameters->transitionMode = 1;
    messageRequestParameters->sizeMode = 2;
    messageRequestParameters->widthOperandPixels = 0xc8;
    messageRequestParameters->heightPixels = 0x38;
    messageRequestParameters->yPlacementOperand = 0x6e;
    sequenceWindow->messageRequestCommand.requestSlotIndex = 1;
    createRequestCommand = &sequenceWindow->messageRequestCommand;
    createRequestCommand->createRequestCallback = UiWindow_CreateAndOpenMessageRequest;
    createRequestCommand->inlineCreationParameterWord = 0;
    createRequestCommand->drawPriorityOffset = 0;
    createRequestCommand->displayControlByte = 0xff;
    createRequestCommand->bf = 1;
    createRequestCommand->requestParameters = &sequenceWindow->messageRequestParameters;
    sequenceWindow->textTransitionSelector = 1;
    sequenceWindow->textTransitionMessageId = (u32)sequenceWindow->fb8 + 0x36b0u;
    UiSequence_SetCommandBuffer(sequenceWindow, (u8 *)sequenceWindow + 0xc0, 0x18);
    UiSequence_AppendCommand(sequenceWindow, 0xb, (s32)&sequenceWindow->resourceRequestCommand);
    UiSequence_AppendCommand(sequenceWindow, 0xe, 0x30000);
    UiSequence_AppendCommand(sequenceWindow, 5, 0);
    UiSequence_AppendCommand(sequenceWindow, 0x16, 0x20011);
    UiSequence_AppendCommand(sequenceWindow, 0x13, (s32)&sequenceWindow->loopRequestSlotIndex);
    UiSequence_AppendCommand(sequenceWindow, 5, 0x1e);
    UiSequence_AppendCommand(sequenceWindow, 0xb, (s32)&sequenceWindow->messageRequestCommand);
    UiSequence_AppendCommand(sequenceWindow, 5, 0x1e);
    UiSequence_AppendCommand(sequenceWindow, 6, 3);
    UiSequence_AppendCommand(sequenceWindow, 0xc, 1);
    UiSequence_AppendCommand(sequenceWindow, 0xd, 1);
    UiSequence_AppendCommand(sequenceWindow, 0x14, 0);
    UiSequence_AppendCommand(sequenceWindow, 0xd, 0);
    if (sequenceWindow->sequenceCreationMode == 0) {
        UiSequence_AppendCommand(sequenceWindow, 0xf, (s32)&sequenceWindow->textTransitionSelector);
        UiSequence_AppendCommand(sequenceWindow, 0x10, 1);
    }
    UiObj_SetRect(sequenceWindow, 0, 0, 0x100, 0xc0);
    UiObj_ShowTree(sequenceWindow);
}
