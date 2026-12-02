#include "menu_widget_kinds.h"


typedef struct {
    u8 descriptorType;
    u8 allocationHeapId;
    u8 pad[2];
    u32 resourceKey;
} MenuWidgetCompositeResourceLoadDescriptor;

extern u8 gMenuWidgetResourceSource;
extern void MI_CpuCopy8(void *, void *, u32);
extern void MI_CpuFill8(void *, u32, u32);
extern u8 MenuWidget_GetCompositePageCount(u32);
extern void MenuWidget_GetEntryResultValues(u32, void *, u32);
extern u8 MenuWidget_BuildEntryGroupDisplayData(u32, void *, u32);
extern void MenuWidget_ApplyCompositeEntrySaveUpdates(void *);
extern void ResourceLoad_RequestDestroy(void *);
extern u32 MenuWidget_BuildPreviewUnitLoadDescriptors(u32, void *, void *, u32);
extern void *ResourceLoad_Start(void *, u32, void *);

u32 MenuWidget_ConfigureCompositeMenu(MenuWidgetCompositeMenu *compositeMenu, u32 menuKind, u32 contentId, void *initialPageSelection)
{
    struct { u8 previewLoadPayloadBytes[0x20]; MenuWidgetCompositeResourceLoadDescriptor contentLoadDescriptor; u8 previewLoadDescriptorBytes[0x20]; } loadStorage;
    u8 descriptorCount = 0;
    u32 stringTableResourceKey;
    u32 stringTableSourceKind;
    if (initialPageSelection != 0) {
        MI_CpuCopy8(initialPageSelection, compositeMenu->initialPageSelection, 2);
    } else {
        MI_CpuFill8(compositeMenu->initialPageSelection, descriptorCount, 2);
    }
    compositeMenu->menuKind = menuKind;
    compositeMenu->contentId = contentId;
    compositeMenu->pageCount = MenuWidget_GetCompositePageCount(compositeMenu->menuKind);
    compositeMenu->pageIndex = compositeMenu->initialPageSelection[0];
    compositeMenu->entryDeficitCode = 9;
    switch (compositeMenu->menuKind) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 8:
    case 9:
        MenuWidget_GetEntryResultValues(compositeMenu->contentId, &compositeMenu->entryResultValues, 0);
        compositeMenu->entryDeficitCode = MenuWidget_BuildEntryGroupDisplayData(compositeMenu->contentId, &compositeMenu->entryGroupDisplayData, 0);
        stringTableSourceKind = 3;
        break;
    case 0:
        stringTableSourceKind = 4;
        break;
    case 7:
        stringTableSourceKind = 5;
        break;
    }
    MenuWidget_ApplyCompositeEntrySaveUpdates(compositeMenu);
    if (compositeMenu->resourceLoadGroup != 0) {
        ResourceLoad_RequestDestroy(compositeMenu->resourceLoadGroup);
        compositeMenu->resourceLoadGroup = 0;
    }
    if (compositeMenu->flags.contentPanelOnly) {
        return 0;
    }
    stringTableResourceKey = stringTableSourceKind | (compositeMenu->contentId << 16);
    loadStorage.contentLoadDescriptor.descriptorType = 6;
    loadStorage.contentLoadDescriptor.allocationHeapId = 0xff;
    loadStorage.contentLoadDescriptor.resourceKey = stringTableResourceKey;
    descriptorCount++;
    if (compositeMenu->menuKind == 5 && gMenuWidgetResourceSource != 2) {
        descriptorCount = descriptorCount + MenuWidget_BuildPreviewUnitLoadDescriptors(compositeMenu->contentId, loadStorage.previewLoadDescriptorBytes, loadStorage.previewLoadPayloadBytes, 4);
    }
    compositeMenu->resourceLoadGroup = ResourceLoad_Start(&loadStorage.contentLoadDescriptor, descriptorCount, compositeMenu);
    compositeMenu->stringTableResourceKey = loadStorage.contentLoadDescriptor.resourceKey;
    return 1;
}
