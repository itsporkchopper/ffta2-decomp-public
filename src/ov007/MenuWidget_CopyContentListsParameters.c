#include "menu_widget_kinds.h"
typedef struct {
    u8 contentMode, menuKind, viewIndex, pad3;
    u16 contentId, pad6;
    u32 stringTable, f;
    u8 initialStringListIndex, initialPreviewListIndex, pad12[2];
    u32 iconSourceData, secondaryIconSourceData, previewResourceLoadGroup;
} MenuWidgetContentListsInitStorage;
void MenuWidget_CopyContentListsParameters(MenuWidgetContentLists *window, MenuWidgetContentListsInitStorage *initArgs) {
    window->contentMode = initArgs->contentMode;
    window->menuKind = initArgs->menuKind;
    window->viewIndex = initArgs->viewIndex;
    window->contentId = initArgs->contentId;
    window->stringTable = initArgs->stringTable;
    window->stringTextAux = initArgs->f;
    window->initialStringListIndex = initArgs->initialStringListIndex;
    window->initialPreviewIndex = initArgs->initialPreviewListIndex;
    window->entryGroupSource = (MenuWidgetEntryGroupDisplayData *)initArgs->secondaryIconSourceData;
    window->iconTextSource = (MenuWidgetEntryResultValues *)initArgs->iconSourceData;
    window->previewResourceLoadGroup = (void *)initArgs->previewResourceLoadGroup;
}
