#include "types.h"

typedef struct {
    u8 pad0[0x84];
    u8 menuKind;
    u8 pad85;
    u16 contentId;
    u8 pageIndex;
    u8 pageCount;
    u8 pad8a[2];
    u32 stringTableResourceKey;
    u8 f90[2];
    u8 pad92[0xd0 - 0x92];
    u8 entryGroupResultCode;
    u8 padd1[0xfc - 0xd1];
    u32 ffc_pad : 4;
    s32 contentPanelOnly : 1;
    void *resourceLoadGroup;
} MenuWidgetCompositeSetupView;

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

u32 MenuWidget_ConfigureCompositeMenu(MenuWidgetCompositeSetupView *compositeMenu, u32 menuKind, u32 contentId, void *src)
{
    struct { u8 previewLoadPayloadBytes[0x20]; MenuWidgetCompositeResourceLoadDescriptor contentLoadDescriptor; u8 previewLoadDescriptorBytes[0x20]; } loadStorage;
    u8 descriptorCount = 0;
    u32 stringTableResourceKey;
    u32 stringTableSourceKind;
    if (src != 0) {
        MI_CpuCopy8(src, compositeMenu->f90, 2);
    } else {
        MI_CpuFill8(compositeMenu->f90, descriptorCount, 2);
    }
    compositeMenu->menuKind = menuKind;
    compositeMenu->contentId = contentId;
    compositeMenu->pageCount = MenuWidget_GetCompositePageCount(compositeMenu->menuKind);
    compositeMenu->pageIndex = compositeMenu->f90[0];
    compositeMenu->entryGroupResultCode = 9;
    switch (compositeMenu->menuKind) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 8:
    case 9:
        MenuWidget_GetEntryResultValues(compositeMenu->contentId, (u8 *)compositeMenu + 0x92, 0);
        compositeMenu->entryGroupResultCode = MenuWidget_BuildEntryGroupDisplayData(compositeMenu->contentId, (u8 *)compositeMenu + 0xb0, 0);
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
    if (compositeMenu->contentPanelOnly) {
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
