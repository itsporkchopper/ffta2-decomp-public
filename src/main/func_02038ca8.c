#include "types.h"

extern u32 data_027e1368;
extern u8 *func_02038b00(s32, s32, s32, s32, s32);
extern void func_02009650(void *, void *, s32);
extern void func_020387f0(void *, void *);

u8 *func_02038ca8(s8 *p, s32 n)
{
    u8 *q = func_02038b00((u8)p[0], (u8)p[1], (u8)p[2], p[3], n - 0xc);
    if (q == 0) return 0;
    func_02009650(p + 0x10, q, n - 0xc);
    func_020387f0(q, q + data_027e1368);
    return (u8 *)p + n;
}
