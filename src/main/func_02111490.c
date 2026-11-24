#include "types.h"

extern struct { u8 f0, f1; u8 pad_a[2]; u16 h4; u8 pad_b[2]; u32 f8; u32 padc; u32 f10; u32 f14; u32 f18; u32 f1c; u32 f20; u32 f24; u32 pad28; u32 f2c; u32 f30; u32 f34; u32 f38; } data_02132634;
extern void ItemInfo_RequestRefresh();

void func_02111490(u32 a)
{
    if (data_02132634.f14 != a) {
        ItemInfo_RequestRefresh();
    }
    data_02132634.f14 = a;
}
