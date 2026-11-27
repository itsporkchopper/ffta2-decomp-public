#include "types.h"

typedef struct {
    u32 f0;
    u32 f4;
    u32 *f8;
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
    u32 f28;
} G;

extern G data_02132410;

extern void ItemMenu_StartEquipmentCostColorUpdateTask(void);

u32 ItemMenu_AdjustEquipmentCostTotal(u32 a)
{
    u32 old = data_02132410.f28;
    u32 v = old + a;
    data_02132410.f28 = v;
    if (v > 99999999) data_02132410.f28 = 99999999;
    ItemMenu_StartEquipmentCostColorUpdateTask();
    return old;
}
