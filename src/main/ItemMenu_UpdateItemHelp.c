#include "ui_object.h"

typedef struct {
    UiObj base;
    u8 unk_7c[0x8];
    u8 panelEventBits;
    u8 pad2[3];
    u32 annotationBuffer[8];
    u8 pad3[0xc8 - 0xa8];
    u32 textStorage;
    u16 fallbackItemId;
} ItemMenuHelpPanelAccess;

typedef struct { u8 refreshRequested : 1; } ItemMenuRefreshBitAccess;
typedef struct { u8 pad[0xa0c]; u16 **selectedItem; } ItemMenuListStateAccess;
typedef struct { u32 f0; u32 layoutResource; ItemMenuListStateAccess *listState; } ItemMenuControlAccess;

extern ItemMenuControlAccess gItemMenuControlStateStorage;
extern u32 UiElement_FindById(void *, u32);
extern void ItemMenu_FormatItemHelp(u32, u32 *, u32, void *, u32);

void ItemMenu_UpdateItemHelp(ItemMenuHelpPanelAccess *helpPanel)
{
    u32 textElements[4];
    u32 itemId;
    if (((ItemMenuRefreshBitAccess *)&helpPanel->panelEventBits)->refreshRequested == 0) return;
    helpPanel->panelEventBits &= ~1;
    textElements[0] = UiElement_FindById(&helpPanel->base.elementStorage, 0xa);
    textElements[1] = UiElement_FindById(&helpPanel->base.elementStorage, 0xb);
    textElements[2] = UiElement_FindById(&helpPanel->base.elementStorage, 0xc);
    textElements[3] = UiElement_FindById(&helpPanel->base.elementStorage, 0xd);
    if (gItemMenuControlStateStorage.listState != 0) {
        itemId = *(u16 *)gItemMenuControlStateStorage.listState->selectedItem;
    } else {
        itemId = helpPanel->fallbackItemId;
    }
    ItemMenu_FormatItemHelp(helpPanel->textStorage, textElements, itemId, helpPanel->annotationBuffer, 0x3e);
}
