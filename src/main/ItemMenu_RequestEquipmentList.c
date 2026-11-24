#include "types.h"
#pragma opt_propagation off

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
extern void ItemMenu_RunEquipmentList(void);
extern void Task_Create(s32 a, void *b, s32 c, s32 d);

void ItemMenu_RequestEquipmentList(u32 a, u8 b)
{
    u32 one = 1;
    u32 st = ((volatile typeof(data_0211e82c) *)&data_0211e82c)->f4;
    data_02132410.f20 = one;
    if (st != 9) return;
    data_02132410.fc = a;
    data_02132410.f10 = b;
    data_02132410.f14 = 0;
    Task_Create(3, ItemMenu_RunEquipmentList, 0x1000, 0xaf);
}
