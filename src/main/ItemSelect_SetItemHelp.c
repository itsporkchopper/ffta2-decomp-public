#include "types.h"
#pragma opt_propagation off

typedef struct {
    u8 pad[0x24];
    u8 layoutData[0x60];
    u16 itemId;
} ItemSelectHelpPanelItemPrefixView;

extern void *UiElement_FindById(void *elementStorage, u32 elementId);
extern void *Msg_GetString(u32 messageId, u32 textOut, s32 *out);
extern void *Text_GetNextSegment(void *text);
extern void UiText_SetString(void *textElement, void *text, s32 v);

void ItemSelect_SetItemHelp(ItemSelectHelpPanelItemPrefixView *helpPanel, u32 itemId)
{
    s32 out;
    u32 messageId = 0x9858;
    void *textElement;
    void *textSegment;

    out = 0;
    helpPanel->itemId = itemId;
    if (itemId != 0xffff) {
        messageId = (u16)(messageId + itemId);
    }
    textElement = UiElement_FindById(helpPanel->layoutData, 10);
    textSegment = Msg_GetString(messageId, 0, &out);
    UiText_SetString(textElement, textSegment, out);
    textElement = UiElement_FindById(helpPanel->layoutData, 11);
    if (textSegment != 0) textSegment = Text_GetNextSegment(textSegment);
    UiText_SetString(textElement, textSegment, out);
    textElement = UiElement_FindById(helpPanel->layoutData, 12);
    if (textSegment != 0) textSegment = Text_GetNextSegment(textSegment);
    UiText_SetString(textElement, textSegment, out);
}
