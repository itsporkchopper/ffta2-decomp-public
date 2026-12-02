#pragma opt_lifetimes off
#include "menu_widget_kinds.h"

extern void MenuWidget_SetupStringList(void *, u32, u32);
extern void MenuWidget_SetupIconTextList(void *);
extern void MenuWidget_SetupUnitPreviewList(void *);
extern void MenuWidget_SetContentListView(void *, u32);
extern u8 ItemIcon_CopyTextureAndGetPaletteIndex(u8 *, u32);
extern void UiList_SetScrollAndSelection(void *, u32, u32, u32);

#pragma opt_strength_reduction off
void MenuWidget_RefreshContentLists(MenuWidgetContentLists *window)
{
    int iconIndex;
    u8 *textureDestination;
    MenuWidget_SetupStringList(window, window->stringTable, window->stringTextAux);
    if (window->menuKind != 0 && window->menuKind != 7) {
        MenuWidget_SetupIconTextList(window);
        MenuWidget_SetupUnitPreviewList(window);
    }
    if (window->contentMode == 0 && (window->menuKind != 0 && window->menuKind != 7)) {
        textureDestination = window->iconTextureBuffer;
        iconIndex = 0;
        goto c1;
    b1:
        window->iconPaletteIndices[iconIndex] = ItemIcon_CopyTextureAndGetPaletteIndex(textureDestination, window->iconTextSource->entries[iconIndex].value);
        textureDestination += 0x80;
        iconIndex++;
    c1:
        if (iconIndex < window->iconTextSource->entryCount) goto b1;
        textureDestination = window->iconTextureBuffer + 0x200;
        iconIndex = 0;
        goto c2;
    b2:
        window->entryGroupIconPaletteIndices[iconIndex] = ItemIcon_CopyTextureAndGetPaletteIndex(textureDestination, window->entryGroupSource->itemRequirements[iconIndex].itemId);
        textureDestination += 0x80;
        iconIndex++;
    c2:
        if (iconIndex < window->entryGroupSource->itemRequirementCount) goto b2;
    }
    MenuWidget_SetContentListView(window, window->viewIndex);
    UiList_SetScrollAndSelection(window->stringList, window->initialStringListIndex, window->initialStringListIndex, 0);
    if (window->menuKind != 0 && window->menuKind != 7) {
        u32 previewIndex = window->initialPreviewIndex;
        if (previewIndex == MENU_WIDGET_CONTENT_NO_PREVIEW_INDEX) {
            previewIndex = 0;
        }
        UiList_SetScrollAndSelection(window->previewList, 0, previewIndex, 0);
    }
}
