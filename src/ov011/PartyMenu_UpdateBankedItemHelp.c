#include "types.h"

typedef struct {
    u32 w0;
    u32 w4;
    u32 flags;
} PartyMenuHelpTextElementView;

typedef struct {
    PartyMenuHelpTextElementView *textElements[4];
    u32 annotationBuffer;
    u8 pad14[0x50 - 0x14];
    void *textStorage;
} PartyMenuBankedItemHelpPanelView;

extern void ItemMenu_FormatItemHelp(void *, void *, s32, void *, s32);

void PartyMenu_UpdateBankedItemHelp(u8 *self, s32 itemId) {
    PartyMenuBankedItemHelpPanelView *helpPanel = *(PartyMenuBankedItemHelpPanelView **)(self + 0x218);
    s32 i;
    if (helpPanel == 0) {
        return;
    }
    i = 0;
    goto cond;
body:
    {
        PartyMenuHelpTextElementView *textElement = helpPanel->textElements[i];
        i++;
        if (textElement != 0) {
            textElement->flags &= ~0x400000;
        }
    }
cond:
    if (i < 4) goto body;
    if (itemId != 0) {
        ItemMenu_FormatItemHelp(helpPanel->textStorage, helpPanel, itemId, &helpPanel->annotationBuffer, 0x3e);
    }
}
