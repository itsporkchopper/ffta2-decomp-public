#include "ui_object.h"
#include "ui_transition_preset.h"
typedef struct { u16 elementIds[7]; } SegmentTextElementIds;
typedef struct { s32 messageId; u8 *creationArguments; u32 recordIndex; } SegmentedTextPanelMessage;
typedef struct {
    SegmentTextElementIds elementIds;
    UiTransitionPreset transitions;
    u16 reserved;
} SegmentedTextPanelPresets;
typedef char SegmentedTextPanelPresetsSizeCheck[(sizeof(SegmentedTextPanelPresets) == 32) ? 1 : -1];
extern const SegmentedTextPanelPresets gEventMessageSegmentTextElementIds;
extern const UiTransitionPreset gEventMessageSegmentedTextPanelTransitionPreset;
extern UiLayoutHeader *UiElements_BuildFromLayout(void *storageArg, u32 resourceArg, s32 layoutId, void *parentObject);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern u32 EventScript_GetMessageData(void);
extern u32 EventScript_GetSecondaryResourceSection(void);
extern void EventMessage_ReadRecord(u32 table, u32 unused, u32 recordIndex, void *recordOut);
extern UiElement *UiElement_FindById(void *elementStorage, u32 elementId);
extern void UiText_SetString(UiElement *textElement, u32 text, u32 textAux);
extern u32 Text_GetNextSegment(u32 encodedText);
extern void UiObj_ConfigureTransitions(void *object, const u8 *descriptors);
extern void UiObj_SetRect(void *object, s32 x, s32 y, u32 width, u32 height);
extern void UiObj_ShowTree(void *treeCursor);
extern s32 Stub_ReturnZero(void *o, s32 a);
#pragma opt_lifetimes off
s32 EventMessage_HandleSegmentedTextPanelMessage(u8 *object, SegmentedTextPanelMessage *message)
{
    u32 textRecord[4];
    SegmentTextElementIds segmentElementIds;
    s32 i;
    u32 encodedText, textAux;
    UiLayoutHeader *layoutRect;
    if (message->messageId == 1) {
        u32 layoutResource = *(u32 *)(message->creationArguments + 0x10);
        if (object == 0) layoutRect = 0;
        else layoutRect = UiElements_BuildFromLayout(&((UiObj *)object)->elementStorage, layoutResource, 0, object);
        segmentElementIds = gEventMessageSegmentTextElementIds.elementIds;
        MI_CpuFill8(textRecord, 0, 0x10);
        {
            u32 messageData = EventScript_GetMessageData();
            EventMessage_ReadRecord(messageData, EventScript_GetSecondaryResourceSection(), message->recordIndex, textRecord);
        }
        encodedText = textRecord[1];
        textAux = textRecord[2];
        UiText_SetString(UiElement_FindById(&((UiObj *)object)->elementStorage, 0), encodedText, textAux);
        i = 0;
        goto c1;
    b1:
        {
            UiElement *segmentElement = UiElement_FindById(&((UiObj *)object)->elementStorage, segmentElementIds.elementIds[i]);
            segmentElement->flagsWord &= ~UI_ELEMENT_FLAG_VISIBLE;
            UiText_SetString(segmentElement, 0, 0);
            i++;
        }
    c1:
        if (i < 7) goto b1;
        if (encodedText != 0) {
            i = 0;
            goto c2;
        b2:
            {
                UiElement *segmentElement;
                encodedText = Text_GetNextSegment(encodedText);
                segmentElement = UiElement_FindById(&((UiObj *)object)->elementStorage, segmentElementIds.elementIds[i]);
                if (encodedText == 0) goto done;
                segmentElement->flagsWord |= UI_ELEMENT_FLAG_VISIBLE;
                UiText_SetString(segmentElement, encodedText, textAux);
                i++;
            }
        c2:
            if (i < 7) goto b2;
        }
    done:
        UiObj_ConfigureTransitions(object, (const u8 *)&gEventMessageSegmentedTextPanelTransitionPreset);
        UiObj_SetRect(object, layoutRect->originX, layoutRect->originY, layoutRect->width, layoutRect->height);
        UiObj_ShowTree(object);
    } else {
        return Stub_ReturnZero(object, 0);
    }
    return 0;
}

// linker-alias: gEventMessageSegmentedTextPanelTransitionPreset gEventMessageSegmentTextElementIds 14 .rodata
// linker-alias: gEventMessageSegmentedTextPanelTransitionPresetUnreferencedStorage gEventMessageSegmentTextElementIds 30 .rodata
const SegmentedTextPanelPresets gEventMessageSegmentTextElementIds = {
    { { 1, 2, 3, 4, 5, 6, 7 } },
    { { { 16, 128, 0, 0, 0 }, { 16, 128, 0, 0, 0 } } },
    0,
};
