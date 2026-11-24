#include "types.h"

extern struct { u8 f0, f1; u8 pad_a[2]; u16 h4; u8 pad_b[2]; u32 f8; u32 fc; u32 f10; u32 f14; u32 f18; u32 f1c; u32 f20; u32 f24; u32 f28; u32 f2c; u32 f30; u32 f34; u32 f38; u8 pad_c[0x5a]; u16 h96; u8 pad_d[4]; u32 f9c; } data_02132634;
extern u32 data_021326d4;
extern u8 data_021326d8[];
extern void ItemInfo_RequestRefresh();
extern void func_020b9d28(void *p, u32 a, u32 b);

void func_0211173c(u32 a)
{
    if (data_021326d4 != 1) {
        ItemInfo_RequestRefresh();
    }
    data_021326d4 = 1;
    func_020b9d28(data_021326d8, data_02132634.f14, a);
}
