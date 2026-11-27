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
} G;

typedef struct {
    u32 f0;
    u32 lo : 16;
    u32 fl : 1;
} P;

extern G gItemMenuControlStateStorage;
extern s32 Inventory_GetOwnedCount(u32 a);

u32 ItemMenu_ReadEquipmentListResult(P *p)
{
    u8 *t;
    if (p != 0 && (t = gItemMenuControlStateStorage.f8) != 0) {
        p->lo = *(u16 *)(t + t[0xa09] * 2 + 8);
        p->f0 = *(u32 *)(gItemMenuControlStateStorage.f8 + 0xa10);
        if (gItemMenuControlStateStorage.f20 == 8 || gItemMenuControlStateStorage.f20 == 0xa) {
            if (Inventory_GetOwnedCount((u16)p->lo) == 99) p->fl = 1;
            else p->fl = 0;
        }
    }
    return gItemMenuControlStateStorage.f20;
}
