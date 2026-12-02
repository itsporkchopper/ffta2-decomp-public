#include "types.h"

// linker-alias: gItemMenuSavedEquipmentListCategoryIndex gShopOverlaySlotId 0x4 .data
// linker-alias: gItemMenuObservedSelectionIndex gShopOverlaySlotId 0x8 .data
// linker-alias: gItemMenuObservedSelectionIndexUnreferencedStorage gShopOverlaySlotId 0x9 .data

typedef struct {
    u32 overlaySlotId;
    s32 savedCategoryIndex;
    u8 observedSelectionIndex;
    u8 selectionIndexUnreferencedStorage[3];
} ShopOverlayAndItemSelectionCache;

ShopOverlayAndItemSelectionCache gShopOverlaySlotId = { 8, 9, 0xff, { 0, 0, 0 } };
