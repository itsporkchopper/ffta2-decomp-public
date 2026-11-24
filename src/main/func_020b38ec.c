#include "types.h"

extern u32 UiList_GetVisibleRowCount(u8 *o);
extern void UiObj_SetRect(u8 *o, s32 a, s32 b, u32 c, u32 d);
extern void func_020b17d0(u8 *p);

void func_020b38ec(u8 *o, s32 n)
{
    u32 v;
    s32 k;
    u8 *p;
    if (o == 0) {
        return;
    }
    v = UiList_GetVisibleRowCount(o) & 0xff;
    if (v == n) {
        return;
    }
    k = *(s16 *)(o + 0x98);
    if (k > n) {
        n = k;
    }
    if (v == n) {
        return;
    }
    UiObj_SetRect(o, *(s16 *)(o + 0x1c), *(s16 *)(o + 0x1e), *(u16 *)(o + 0x20), (u16)(*(s16 *)(o + 0x96) * n));
    *(u8 *)(*(u8 **)(o + 0x7c) + 0x34) = n;
    p = *(u8 **)(o + 0x7c);
    if (p != 0) {
        func_020b17d0(p + 0x24);
    }
}
