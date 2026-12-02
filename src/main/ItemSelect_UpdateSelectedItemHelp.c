#include "types.h"

typedef struct {
    u8 pad[0x3fc];
    void *itemListPanel;
    void *helpPanel;
} O;

extern u32 ItemSelect_GetSelectedItem(void *listPanel);
extern void ItemSelect_SetItemHelp(void *helpPanel, u32 itemId);

void ItemSelect_UpdateSelectedItemHelp(O *selector)
{
    void *itemListPanel = selector->itemListPanel;
    if (itemListPanel == 0 || selector->helpPanel == 0) return;
    ItemSelect_SetItemHelp(selector->helpPanel, ItemSelect_GetSelectedItem(itemListPanel));
}
