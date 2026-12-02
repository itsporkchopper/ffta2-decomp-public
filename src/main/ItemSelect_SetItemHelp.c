#include "ui_object.h"
#pragma opt_propagation off

typedef struct {
    UiObj base;
    u8 unk_7c[0x8];
    u16 itemId;
} ItemSelectHelpPanelItemPrefixView;

extern void *UiElement_FindById(void *elementStorage, u32 elementId);
extern void *Msg_GetString(u32 messageId, u32 textOut, s32 *out);
extern void *Text_GetNextSegment(void *text);
extern void UiText_SetString(void *textElement, void *text, s32 textAux);

void ItemSelect_SetItemHelp(ItemSelectHelpPanelItemPrefixView *helpPanel, u32 itemId)
{
    s32 textAux;
    u32 messageId = 0x9858;
    void *textElement;
    void *textSegment;

    textAux = 0;
    helpPanel->itemId = itemId;
    if (itemId != 0xffff) {
        messageId = (u16)(messageId + itemId);
    }
    textElement = UiElement_FindById(&helpPanel->base.elementStorage, 10);
    textSegment = Msg_GetString(messageId, 0, &textAux);
    UiText_SetString(textElement, textSegment, textAux);
    textElement = UiElement_FindById(&helpPanel->base.elementStorage, 11);
    if (textSegment != 0) textSegment = Text_GetNextSegment(textSegment);
    UiText_SetString(textElement, textSegment, textAux);
    textElement = UiElement_FindById(&helpPanel->base.elementStorage, 12);
    if (textSegment != 0) textSegment = Text_GetNextSegment(textSegment);
    UiText_SetString(textElement, textSegment, textAux);
}
