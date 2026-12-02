#pragma opt_lifetimes off
#include "item_data.h"

typedef struct {
    u8 pad0[8];
    u32 packedElementAttributes;
    u8 padc[0xc];
    u32 textStorage;
    u8 pad1c[0xb];
    u8 usesExternalBuffer;
} ItemMenuHelpTextElementView;

extern u32 Msg_GetString(u32 messageId, u32 textAddressOut, u32 *out2);
extern void UiText_SetString(ItemMenuHelpTextElementView *textElement, u32 textAddress, u32 textAux);
extern s32 Text_CountExpandedUnits(u32 text);
extern u32 Text_GetNextSegment(u32 encodedText);
extern void Text_Copy(u8 *destination, u32 source);
extern void Text_Concat(u8 *destination, u8 *firstSource, u32 secondSource);
extern BOOL ItemData_IsWeapon(u32 itemId);

void ItemMenu_FormatItemHelp(u32 textStorage, u32 textElements, u32 itemId, u8 *annotationBuffer)
{
    u32 h;
    s32 ok;
    ItemDataRecord *itemRecord = 0;
    s32 i;
    u32 annotationText;
    ItemMenuHelpTextElementView *secondSegmentElement;
    ItemMenuHelpTextElementView *firstElement;
    u32 sz = 0;
    ItemMenuHelpTextElementView *annotationElement;
    ItemMenuHelpTextElementView *thirdSegmentElement;
    ItemMenuHelpTextElementView *firstSegmentElement;
    h = textElements;
    if (itemId != 0 && itemId < 0x19c) ok = 1; else ok = 0;
    if (ok != 0) itemRecord = ItemData_GetRecord(itemId);
    i = 0;
    goto initial_loop_test;
initial_loop_body:
    { ItemMenuHelpTextElementView *textElement = ((ItemMenuHelpTextElementView **)h)[i]; i++; textElement->usesExternalBuffer = 1; }
initial_loop_test:
    if (i < 4) goto initial_loop_body;
    firstElement = ((ItemMenuHelpTextElementView **)h)[0];
    secondSegmentElement = ((ItemMenuHelpTextElementView **)h)[1];
    annotationElement = ((ItemMenuHelpTextElementView **)h)[2];
    thirdSegmentElement = ((ItemMenuHelpTextElementView **)h)[3];
    firstSegmentElement = firstElement;
    if (itemId != 0 && itemRecord != 0 && itemRecord->unk_12 != 0) {
        firstSegmentElement = secondSegmentElement;
        secondSegmentElement = thirdSegmentElement;
        thirdSegmentElement = firstElement;
    }
    h = Msg_GetString((u16)(itemId + 0x9858), 0, &sz);
    firstSegmentElement->textStorage = textStorage;
    UiText_SetString(firstSegmentElement, h, sz);
    firstSegmentElement->packedElementAttributes |= 0x400000;
    if (h != 0) textStorage += (u32)Text_CountExpandedUnits(h) << 6;
    if (h != 0) h = Text_GetNextSegment(h);
    secondSegmentElement->textStorage = textStorage;
    UiText_SetString(secondSegmentElement, h, 0);
    secondSegmentElement->packedElementAttributes |= 0x400000;
    if (h != 0) textStorage += (u32)Text_CountExpandedUnits(h) << 6;
    if (h != 0) h = Text_GetNextSegment(h);
    thirdSegmentElement->textStorage = textStorage;
    UiText_SetString(thirdSegmentElement, h, 0);
    thirdSegmentElement->packedElementAttributes |= 0x400000;
    if (itemId != 0 && itemRecord != 0) {
        annotationText = Msg_GetString((u16)(itemRecord->type + 0x4662), 0, &sz);
        Text_Copy(annotationBuffer, annotationText);
        if (ItemData_IsWeapon(itemId) != 0) {
            if (itemRecord->flags.bits.flag00 == 1) {
                annotationText = Msg_GetString(0x4661, 0, &sz);
                Text_Concat(annotationBuffer, annotationBuffer, annotationText);
            } else {
                annotationText = Msg_GetString(0x4660, 0, &sz);
                Text_Concat(annotationBuffer, annotationBuffer, annotationText);
            }
        }
        if (itemRecord->unk_04 != 0) {
            annotationText = Msg_GetString(0x465f, 0, &sz);
            Text_Concat(annotationBuffer, annotationBuffer, annotationText);
            annotationText = Msg_GetString((u16)(itemRecord->unk_04 + 0x46bc), 0, &sz);
            Text_Concat(annotationBuffer, annotationBuffer, annotationText);
        }
        if (itemRecord->unk_12 != 0) {
            h = Msg_GetString((u16)(itemRecord->unk_12 + 0x46c4), 0, &sz);
            UiText_SetString(thirdSegmentElement, h, sz);
        }
        if (h != 0) textStorage += (u32)Text_CountExpandedUnits(h) << 6;
        annotationElement->textStorage = textStorage;
        UiText_SetString(annotationElement, annotationBuffer, sz);
    } else {
        if (itemId >= 0x19c && itemId < 0x1af) ok = 1; else ok = 0;
        if (ok != 0) {
            if (h != 0) textStorage += (u32)Text_CountExpandedUnits(h) << 6;
            annotationElement->textStorage = textStorage;
            UiText_SetString(annotationElement, Msg_GetString(0x4686, 0, &sz), sz);
        } else {
            UiText_SetString(annotationElement, 0, 0);
        }
    }
    annotationElement->packedElementAttributes |= 0x400000;
}
