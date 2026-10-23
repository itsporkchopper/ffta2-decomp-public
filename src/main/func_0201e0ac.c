#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
#pragma opt_common_subs off
#include "types.h"

extern s32 data_02125fd0;
extern u32 data_02125fd4;
extern u8 data_02125a3c[];
extern u8 data_02125a40[];
extern u8 data_02125a44[];
extern u32 data_0211e9c8[];
extern u32 data_02125e4c;
extern u8 data_02125e50[];
extern u8 data_02125f10[];
extern u8 data_027e0868[];
extern u8 data_027e1068[];
extern void func_02006eec(void);
extern void func_020073f8(u32 a, u32 b);
extern void func_0201def8(s32 i);
extern void func_02007034(void *t, void *fn, u32 arg, void *stk, u32 size, u32 prio);

void func_0201e0ac(u32 a)
{
    u8 *b44 = data_02125a44;
    u8 *b3c = data_02125a3c;
    u8 *b40 = data_02125a40;
    s32 j;
    s32 i = 0;
    u32 off;
    data_02125fd0 = 0;
    data_02125fd4 = 0;
    goto ocond;
obody:
    off = i * 0x208;
    *(u32 *)(b3c + off) = 0;
    *(u32 *)(b40 + off) = 0;
    j = 0;
    goto icond;
ibody:
    *(u32 *)(b44 + off + j * 16) = 0;
    j++;
icond:
    if (j < 0x20) goto ibody;
    i++;
ocond:
    if (i < 2) goto obody;
    func_02006eec();
    data_02125e4c = data_0211e9c8[1];
    func_020073f8(data_0211e9c8[1], a);
    func_02007034(data_02125e50, func_0201def8, 0, data_027e0868, 0x800, 0x14);
    func_02007034(data_02125f10, func_0201def8, 1, data_027e1068, 0x800, 0x16);
}
