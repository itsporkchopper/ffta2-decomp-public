#include "ui_sequence_request.h"
#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_strength_reduction off
#pragma opt_common_subs off

typedef struct { u8 commandType; s32 operand; } UiChildSequenceCommand;
typedef struct { u8 requestSlotIndex; UiSequenceRequestConstructor createRequestCallback; s32 inlineCreationParameterWord; u16 drawPriorityOffset; u8 b146; u8 b147; void *requestCreationData; } UiChildSequenceCreateRequestDescriptor;
typedef struct { u8 pad[0x24]; u16 messageId; void *callbackHost; u8 pad2[8]; } UiChildSequenceMessageRequestParametersView;
typedef struct { u8 pad[0x4c]; u16 choiceCount; void *callbackHost; } UiChildSequenceChoiceRequestParametersView;
typedef struct {
    u8 pad0[0x7c];
    s32 callbackHostAddress;
    u8 pad1[0x20];
    u8 commandCount;
    u8 pad2[0xb];
    u8 builtCommandCount;
    UiChildSequenceCommand commandStorage[17];
    UiChildSequenceCreateRequestDescriptor childRequestDescriptors[3];
    UiChildSequenceMessageRequestParametersView firstMessageRequestParameters;
    UiChildSequenceMessageRequestParametersView secondMessageRequestParameters;
    UiChildSequenceChoiceRequestParametersView choiceRequestParameters;
} UiChildRequestSequenceHostView;
typedef struct { s32 messageCode; s32 childRequestIndex; void *requestParameters; } UiChildRequestConfigurationMessage;

extern void MI_CpuFill8(void *, s32, s32);
extern s32 UiObj_CallHandler(s32, UiChildRequestConfigurationMessage *);
extern void UiSequence_SetCommands(UiChildRequestSequenceHostView *, UiChildSequenceCommand *, s32);
extern void UiObj_SetRect(UiChildRequestSequenceHostView *, s32, s32, s32, s32);
extern void UiObj_ShowTree(UiChildRequestSequenceHostView *);

void UiWindow_BuildChildRequestSequence(UiChildRequestSequenceHostView *sequenceHost, u8 *sequenceSpecBytes)
{
    UiChildRequestConstructorTable requestConstructors = gUiWindowChildRequestConstructors;
    UiChildRequestConfigurationMessage configurationMessage;
    s32 usedRequestSlots[3];
    u16 configurationResult;
    s32 *usedSlotFlags = usedRequestSlots;
    s32 entryIndex;
    UiChildSequenceCommand *commandCursor;

    usedSlotFlags[0] = 0;
    usedSlotFlags[1] = 0;
    usedSlotFlags[2] = 0;
    entryIndex = 0;
    sequenceHost->commandCount = 0;
    commandCursor = sequenceHost->commandStorage;
    goto c1;
b1:
    usedSlotFlags[sequenceSpecBytes[entryIndex * 2 + 1]] = 1;
    commandCursor[0].commandType = 5;
    commandCursor[0].operand = sequenceSpecBytes[entryIndex * 2 + 2];
    sequenceHost->builtCommandCount++;
    commandCursor[1].commandType = 0xb;
    commandCursor[1].operand = (s32)&sequenceHost->childRequestDescriptors[sequenceSpecBytes[entryIndex * 2 + 1]];
    entryIndex++;
    commandCursor += 2;
    sequenceHost->builtCommandCount++;
c1:
    if (entryIndex < sequenceSpecBytes[0]) goto b1;

    commandCursor->commandType = 4;
    entryIndex = 0;
    commandCursor->operand = 0;
    sequenceHost->builtCommandCount++;
    commandCursor++;
    goto c2;
b2:
    commandCursor[0].commandType = 5;
    commandCursor[0].operand = sequenceSpecBytes[entryIndex * 2 + 8];
    sequenceHost->builtCommandCount++;
    commandCursor[1].commandType = 0xc;
    commandCursor[1].operand = sequenceSpecBytes[entryIndex * 2 + 7];
    entryIndex++;
    commandCursor += 2;
    sequenceHost->builtCommandCount++;
c2:
    if (entryIndex < sequenceSpecBytes[0]) goto b2;

    entryIndex = 0;
    goto c3;
b3:
    commandCursor->commandType = 0xd;
    commandCursor->operand = sequenceSpecBytes[entryIndex * 2 + 7];
    entryIndex++;
    commandCursor++;
    sequenceHost->builtCommandCount++;
c3:
    if (entryIndex < sequenceSpecBytes[0]) goto b3;

    commandCursor->commandType = 0xa;
    entryIndex = 0;
    commandCursor->operand = 0;
    sequenceHost->builtCommandCount++;
    goto c4;
b4:
    sequenceHost->childRequestDescriptors[entryIndex].requestSlotIndex = entryIndex;
    sequenceHost->childRequestDescriptors[entryIndex].createRequestCallback = requestConstructors.createRequestCallbacks[entryIndex];
    sequenceHost->childRequestDescriptors[entryIndex].inlineCreationParameterWord = 0;
    sequenceHost->childRequestDescriptors[entryIndex].drawPriorityOffset = 0;
    sequenceHost->childRequestDescriptors[entryIndex].b146 = 0xff;
    sequenceHost->childRequestDescriptors[entryIndex].b147 = entryIndex;
    entryIndex++;
c4:
    if (entryIndex < 3) goto b4;

    configurationMessage.messageCode = 0x12;
    if (usedRequestSlots[0] != 0) {
        MI_CpuFill8(&sequenceHost->firstMessageRequestParameters, 0, 0x34);
        configurationMessage.childRequestIndex = 0;
        configurationMessage.requestParameters = &sequenceHost->firstMessageRequestParameters;
        configurationResult = UiObj_CallHandler(sequenceHost->callbackHostAddress, &configurationMessage);
        sequenceHost->firstMessageRequestParameters.callbackHost = sequenceHost;
        sequenceHost->firstMessageRequestParameters.messageId = configurationResult;
        sequenceHost->childRequestDescriptors[0].requestCreationData = &sequenceHost->firstMessageRequestParameters;
    }
    if (usedRequestSlots[1] != 0) {
        MI_CpuFill8(&sequenceHost->choiceRequestParameters, 0, 0x54);
        configurationMessage.childRequestIndex = 1;
        configurationMessage.requestParameters = &sequenceHost->choiceRequestParameters;
        configurationResult = UiObj_CallHandler(sequenceHost->callbackHostAddress, &configurationMessage);
        sequenceHost->choiceRequestParameters.callbackHost = sequenceHost;
        sequenceHost->choiceRequestParameters.choiceCount = configurationResult;
        sequenceHost->childRequestDescriptors[1].requestCreationData = &sequenceHost->choiceRequestParameters;
    }
    if (usedRequestSlots[2] != 0) {
        MI_CpuFill8(&sequenceHost->secondMessageRequestParameters, 0, 0x34);
        configurationMessage.childRequestIndex = 2;
        configurationMessage.requestParameters = &sequenceHost->secondMessageRequestParameters;
        configurationResult = UiObj_CallHandler(sequenceHost->callbackHostAddress, &configurationMessage);
        if (configurationResult == 0xffff) {
            sequenceHost->childRequestDescriptors[2].requestCreationData = 0;
        } else {
            sequenceHost->childRequestDescriptors[2].requestCreationData = &sequenceHost->secondMessageRequestParameters;
            sequenceHost->secondMessageRequestParameters.callbackHost = sequenceHost;
            sequenceHost->secondMessageRequestParameters.messageId = configurationResult;
        }
    }
    UiSequence_SetCommands(sequenceHost, sequenceHost->commandStorage, sequenceHost->builtCommandCount);
    UiObj_SetRect(sequenceHost, 0, 0, 0x100, 0xc0);
    UiObj_ShowTree(sequenceHost);
}
