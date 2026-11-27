#include "types.h"

extern u8 *UiElement_FindById(u8 *, s32);
extern void UiText_SetPaletteIndex(u8 *, s32);
extern u32 Msg_GetString(u32, s32, s32);
extern u32 Text_GetNextSegment(u32);
extern void UiText_SetString(u8 *, u32, s32);

void CharaMake_UpdateMessageText(u8 *self) {
    u8 *messageWindow = *(u8 **)(self + 0x14);
    u8 *singleTextElement, *firstSegmentElement, *secondSegmentElement;
    u32 messageText, secondSegment;
    if (messageWindow == 0) return;
    singleTextElement = UiElement_FindById(messageWindow + 0x24, 0xc);
    *(u32 *)(singleTextElement + 8) &= ~0x400000;
    firstSegmentElement = UiElement_FindById(messageWindow + 0x24, 0xd);
    *(u32 *)(firstSegmentElement + 8) &= ~0x400000;
    secondSegmentElement = UiElement_FindById(messageWindow + 0x24, 0xe);
    *(u32 *)(secondSegmentElement + 8) &= ~0x400000;
    UiText_SetPaletteIndex(singleTextElement, 8);
    UiText_SetPaletteIndex(firstSegmentElement, 8);
    UiText_SetPaletteIndex(secondSegmentElement, 8);
    secondSegment = 0;
    if (((u16 *)(self + 0x1c))[self[0x27]] == 0xffff) return;
    messageText = Msg_GetString(((u16 *)(self + 0x1c))[self[0x27]], 0, 0);
    if (messageText != 0) secondSegment = Text_GetNextSegment(messageText);
    if (messageText != 0 && secondSegment != 0) {
        UiText_SetString(firstSegmentElement, messageText, 0);
        UiText_SetString(secondSegmentElement, secondSegment, 0);
        *(u32 *)(firstSegmentElement + 8) |= 0x400000;
        *(u32 *)(secondSegmentElement + 8) |= 0x400000;
    } else {
        UiText_SetString(singleTextElement, messageText, 0);
        *(u32 *)(singleTextElement + 8) |= 0x400000;
    }
}
