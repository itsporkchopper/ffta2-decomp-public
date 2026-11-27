#include "types.h"

typedef struct {
    u8 pad0[0x24];
    u8 layoutData[0x84 - 0x24];
    u8 f84;
    u8 pad2[3];
    u32 annotationBuffer[8];
    u8 pad3[0xc8 - 0xa8];
    u32 textStorage;
    u16 fallbackItemId;
} S;

typedef struct { u8 refreshRequested : 1; } Fl;
typedef struct { u8 pad[0xa0c]; u16 **selectedItem; } G;
typedef struct { u32 f0; u32 f4; G *listState; } H;

extern H gItemMenuControlStateStorage;
extern u32 UiElement_FindById(void *, u32);
extern void ItemMenu_FormatItemHelp(u32, u32 *, u32, void *, u32);

void ItemMenu_UpdateItemHelp(S *helpPanel)
{
    u32 textElements[4];
    u32 itemId;
    if (((Fl *)&helpPanel->f84)->refreshRequested == 0) return;
    helpPanel->f84 &= ~1;
    textElements[0] = UiElement_FindById(helpPanel->layoutData, 0xa);
    textElements[1] = UiElement_FindById(helpPanel->layoutData, 0xb);
    textElements[2] = UiElement_FindById(helpPanel->layoutData, 0xc);
    textElements[3] = UiElement_FindById(helpPanel->layoutData, 0xd);
    if (gItemMenuControlStateStorage.listState != 0) {
        itemId = *(u16 *)gItemMenuControlStateStorage.listState->selectedItem;
    } else {
        itemId = helpPanel->fallbackItemId;
    }
    ItemMenu_FormatItemHelp(helpPanel->textStorage, textElements, itemId, helpPanel->annotationBuffer, 0x3e);
}
