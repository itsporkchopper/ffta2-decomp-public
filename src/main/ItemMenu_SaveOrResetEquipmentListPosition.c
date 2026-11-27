#include "types.h"

typedef struct {
    u32 f0;
    u32 f4;
    u8 *f8;
    u32 fc;
    u8 f10;
    u8 f11;
    u8 f12;
    u8 pad13;
    u32 f14;
    u32 pad18;
    u32 pad1c;
    u32 f20;
    u32 f24;
} G;

extern G gItemMenuControlStateStorage;

extern struct { u32 f0; u32 f4; } gShopOverlaySlotId;

void ItemMenu_SaveOrResetEquipmentListPosition(s32 a)
{
    gItemMenuControlStateStorage.f20 = 4;
    if (a != 0) {
        gItemMenuControlStateStorage.f12 = gItemMenuControlStateStorage.f8[0xa09];
        gShopOverlaySlotId.f4 = *(u32 *)(gItemMenuControlStateStorage.f8 + 0xa10);
        gItemMenuControlStateStorage.f11 = (gItemMenuControlStateStorage.f8 + *(u32 *)(gItemMenuControlStateStorage.f8 + 0xa10))[0xa1c];
        return;
    }
    gItemMenuControlStateStorage.f12 = 0;
    gShopOverlaySlotId.f4 = 9;
    gItemMenuControlStateStorage.f11 = 0;
}
