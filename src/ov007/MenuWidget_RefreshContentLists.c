#pragma opt_lifetimes off
#include "types.h"

extern void MenuWidget_SetupStringList(void *, u32, u32);
extern void MenuWidget_SetupIconTextList(void *);
extern void MenuWidget_SetupUnitPreviewList(void *);
extern void MenuWidget_SetContentListView(void *, u32);
extern u8 ItemIcon_CopyTextureAndGetPaletteIndex(u8 *, u32);
extern void UiList_SetScrollAndSelection(u32, u32, u32, u32);

typedef struct {
    u8 pad0[5];
    u8 f5;
    u8 pad6[2];
    u8 f8;
} T;

typedef struct {
    u8 pad0[6];
    u16 f6;
    u16 fa;
} E4;

typedef struct {
    u8 pad0[0x84];
    u8 f84;
    u8 pad85;
    u8 menuKind;
    u8 viewIndex;
    u8 pad88[0x1d7 - 0x88];
    u8 initialStringListIndex;
    u32 stringTable;
    u32 f1dc;
    u8 pad1e0[0x2e0 - 0x1e0];
    u8 iconPaletteIndices[4];
    u8 secondaryIconPaletteIndices[4];
    u8 *iconTextureBuffer;
    u32 f2ec;
    u8 *iconSourceData;
    u8 pad2f4[0x30a - 0x2f4];
    u8 initialPreviewListIndex;
    u8 pad30b[0x3e4 - 0x30b];
    u32 stringListState;
    u8 pad3e8[8];
    u32 previewListState;
    u32 pad3f4;
    u8 *secondaryIconSourceData;
} MenuWidgetContentListsAccess;

#pragma opt_strength_reduction off
void MenuWidget_RefreshContentLists(MenuWidgetContentListsAccess *window)
{
    int iconIndex;
    u8 *textureDestination;
    MenuWidget_SetupStringList(window, window->stringTable, window->f1dc);
    if (window->menuKind != 0 && window->menuKind != 7) {
        MenuWidget_SetupIconTextList(window);
        MenuWidget_SetupUnitPreviewList(window);
    }
    if (window->f84 == 0 && (window->menuKind != 0 && window->menuKind != 7)) {
        textureDestination = window->iconTextureBuffer;
        iconIndex = 0;
        goto c1;
    b1:
        window->iconPaletteIndices[iconIndex] = ItemIcon_CopyTextureAndGetPaletteIndex(textureDestination, *(u16 *)(window->iconSourceData + iconIndex * 4 + 6));
        textureDestination += 0x80;
        iconIndex++;
    c1:
        if (iconIndex < window->iconSourceData[5]) goto b1;
        textureDestination = window->iconTextureBuffer + 0x200;
        iconIndex = 0;
        goto c2;
    b2:
        window->secondaryIconPaletteIndices[iconIndex] = ItemIcon_CopyTextureAndGetPaletteIndex(textureDestination, *(u16 *)(window->secondaryIconSourceData + iconIndex * 4 + 0xa));
        textureDestination += 0x80;
        iconIndex++;
    c2:
        if (iconIndex < window->secondaryIconSourceData[8]) goto b2;
    }
    MenuWidget_SetContentListView(window, window->viewIndex);
    UiList_SetScrollAndSelection(window->stringListState, window->initialStringListIndex, window->initialStringListIndex, 0);
    if (window->menuKind != 0 && window->menuKind != 7) {
        u32 previewIndex = window->initialPreviewListIndex;
        if (previewIndex == 0xff) {
            previewIndex = 0;
        }
        UiList_SetScrollAndSelection(window->previewListState, 0, previewIndex, 0);
    }
}
