#include "types.h"

extern void WH_ChangeSysState(s32 a);
extern void WH_SetError(s32 a);
extern u16 func_ov013_02135758(u16 a);
extern u16 data_ov013_0213e56a;
extern u16 data_ov013_0213e568;

void func_ov013_021357ec(u8 *a)
{
    u16 r;
    u16 x;
    u16 y;
    u16 z;
    if (*(u16 *)(a + 2) != 0) {
        WH_SetError(*(u16 *)(a + 2));
        WH_ChangeSysState(9);
        return;
    }
    x = *(u16 *)(a + 0xa);
    z = *(u16 *)(a + 8);
    if (data_ov013_0213e56a > x) {
        data_ov013_0213e56a = x;
        data_ov013_0213e568 = 1 << (z - 1);
    } else if (data_ov013_0213e56a == x) {
        data_ov013_0213e568 |= 1 << (z - 1);
    }
    r = func_ov013_02135758(z + 1);
    if (r == 0x18) {
        WH_ChangeSysState(7);
        return;
    }
    if (r == 2) return;
    WH_ChangeSysState(9);
}
