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

extern G data_02132410;

extern struct { u32 f0; u32 f4; } data_0211e82c;

void ItemMenu_SaveOrResetEquipmentListPosition(s32 a)
{
    data_02132410.f20 = 4;
    if (a != 0) {
        data_02132410.f12 = data_02132410.f8[0xa09];
        data_0211e82c.f4 = *(u32 *)(data_02132410.f8 + 0xa10);
        data_02132410.f11 = (data_02132410.f8 + *(u32 *)(data_02132410.f8 + 0xa10))[0xa1c];
        return;
    }
    data_02132410.f12 = 0;
    data_0211e82c.f4 = 9;
    data_02132410.f11 = 0;
}
