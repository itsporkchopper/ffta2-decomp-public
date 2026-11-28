#include "types.h"

extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern u32 Msg_GetString(u32 messageId, u32 textOut, u32 c);
extern void Text_Copy(void *destination, u32 source);
extern void Text_ConcatFirstSegments(void *destination, void *prefixText, u32 suffixText);
extern void UiTextPanel_SetStringById(u32 panelId, void *encodedText);
extern u8 gMenuWidgetIndexedPanelTextPrefix[];
extern u16 gMenuWidgetOptionalTextSuffixMessageIds[];

void MenuWidget_UpdateIndexedTextPanel(u8 *indexedTextPanel, u32 viewId)
{
    u32 messageText;
    u32 suffixMessageId;
    if (indexedTextPanel == 0) return;
    if (indexedTextPanel[0x7c] != 3) return;
    if (viewId >= 7) return;
    indexedTextPanel[0x84] = viewId;
    MI_CpuFill8(gMenuWidgetIndexedPanelTextPrefix, 0, 0x3e);
    messageText = Msg_GetString(0x4274, 0, 0);
    Text_Copy(gMenuWidgetIndexedPanelTextPrefix, messageText);
    suffixMessageId = gMenuWidgetOptionalTextSuffixMessageIds[viewId];
    if (suffixMessageId != 0xffff) {
        messageText = Msg_GetString(suffixMessageId, 0, 0);
        Text_ConcatFirstSegments(gMenuWidgetIndexedPanelTextPrefix, gMenuWidgetIndexedPanelTextPrefix, messageText);
    }
    UiTextPanel_SetStringById(0x63, gMenuWidgetIndexedPanelTextPrefix);
}
