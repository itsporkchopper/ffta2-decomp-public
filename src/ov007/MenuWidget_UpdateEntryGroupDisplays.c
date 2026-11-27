#pragma opt_propagation off
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#include "types.h"
typedef struct {
    u16 a;
    u8 b;
    u8 pad;
} MenuWidgetEntryGroupDisplayItem;
typedef struct {
    u8 itemCount;
    u8 pad;
    MenuWidgetEntryGroupDisplayItem items[4];
} MenuWidgetEntryGroupDisplayStorage;
typedef struct {
    u8 pad[0x8];
    u32 flags;
} MenuWidgetElementFlagAccess;
typedef struct {
    u8 pad0[8];
    u8 group0Count;
    u8 pad1;
    struct { u16 a; u8 b; u8 pad; } group0Items[2];
    u8 group1Count;
    struct { u8 a; u8 b; } group1Items[4];
    u8 group2Count;
    u8 group2Values[4];
} MenuWidgetEntryGroupsAccess;
extern u8 gMenuWidgetEntryGroup0DisplayRowsStorage[];
extern u8 gMenuWidgetEntryGroup0DisplayHeader[];
extern u8 gMenuWidgetEntryGroup1DisplayPreset[];
extern u8 gMenuWidgetEntryGroup2DisplayHeaderAndRowsStorage[];
extern u32 ResourceLoad_GetItemIconTexture(u32 a);
extern MenuWidgetElementFlagAccess *UiElement_FindById(void *a, u32 b);
extern void UiImage_SetTexture(void *a, u32 b);
extern void UiText_Clear(void *a);
extern void MenuWidget_UpdateEntryGroupDisplay(void *a, u32 b, void *c, void *d, u32 e);

typedef struct {
    u8 pad[0x3f8];
    MenuWidgetEntryGroupsAccess *entryGroups;
    u32 f3fc;
    u32 resourceLoadGroup;
} MenuWidgetEntryGroupDisplayAccess;

void MenuWidget_UpdateEntryGroupDisplays(MenuWidgetEntryGroupDisplayAccess *window, u32 displayFlag) {
    MenuWidgetEntryGroupDisplayStorage displayStorage;
    signed long itemIndex;
    MenuWidgetElementFlagAccess *textElement;
    u32 loadedResource;
    if (window->entryGroups == 0) {
        return;
    }
    loadedResource = ResourceLoad_GetItemIconTexture(window->resourceLoadGroup);
    displayStorage.itemCount = window->entryGroups->group0Count;
    itemIndex = 0;
    goto C1;
B1:
    displayStorage.items[itemIndex].a = window->entryGroups->group0Items[itemIndex].a;
    displayStorage.items[itemIndex].b = window->entryGroups->group0Items[itemIndex].b;
    UiImage_SetTexture(UiElement_FindById((u8 *)window + 0x24, *(u16 *)(gMenuWidgetEntryGroup0DisplayRowsStorage + itemIndex * 10)), loadedResource);
    itemIndex++;
C1:
    if (itemIndex < displayStorage.itemCount) goto B1;
    goto F1;
G1:
    displayStorage.items[itemIndex].b = 0xff;
    itemIndex++;
F1:
    if (itemIndex < 4) goto G1;
    MenuWidget_UpdateEntryGroupDisplay(window, 0, gMenuWidgetEntryGroup0DisplayHeader, &displayStorage, displayFlag);
    displayStorage.itemCount = window->entryGroups->group1Count;
    itemIndex = 0;
    goto C2;
B2:
    displayStorage.items[itemIndex].a = window->entryGroups->group1Items[itemIndex].a;
    displayStorage.items[itemIndex].b = window->entryGroups->group1Items[itemIndex].b;
    itemIndex++;
C2:
    if (itemIndex < displayStorage.itemCount) goto B2;
    goto F2;
G2:
    displayStorage.items[itemIndex].b = 0xff;
    itemIndex++;
F2:
    if (itemIndex < 4) goto G2;
    MenuWidget_UpdateEntryGroupDisplay(window, 1, gMenuWidgetEntryGroup1DisplayPreset, &displayStorage, displayFlag);
    displayStorage.itemCount = window->entryGroups->group2Count;
    itemIndex = 0;
    goto C3;
B3:
    displayStorage.items[itemIndex].a = window->entryGroups->group2Values[itemIndex];
    displayStorage.items[itemIndex].b = 0xff;
    itemIndex++;
C3:
    if (itemIndex < displayStorage.itemCount) goto B3;
    goto F3;
G3:
    displayStorage.items[itemIndex].b = 0xff;
    itemIndex++;
F3:
    if (itemIndex < 4) goto G3;
    MenuWidget_UpdateEntryGroupDisplay(window, 2, gMenuWidgetEntryGroup2DisplayHeaderAndRowsStorage, &displayStorage, displayFlag);
    textElement = UiElement_FindById((u8 *)window + 0x24, 0x3f);
    textElement->flags &= ~0x400000;
    UiText_Clear(textElement);
    textElement = UiElement_FindById((u8 *)window + 0x24, 0x40);
    textElement->flags &= ~0x400000;
    UiText_Clear(textElement);
}
