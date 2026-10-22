#include "types.h"

extern void func_02009594(void *a, u32 b, u32 c);
extern u32 func_020850f8(u32 a, u32 b, u32 c);
extern void func_0204abc8(void *a, u32 b);
extern void func_0204acf4(void *a, void *b, u32 c);
extern void func_020e0d58(u32 a, void *b);
extern u8 data_ov007_02142984[];
extern u16 data_ov007_021425ea[];

void func_ov007_02136df4(u8 *p, u32 idx)
{
    u32 r;
    u32 v;
    if (p == 0) return;
    if (p[0x7c] != 3) return;
    if (idx >= 7) return;
    p[0x84] = idx;
    func_02009594(data_ov007_02142984, 0, 0x3e);
    r = func_020850f8(0x4274, 0, 0);
    func_0204abc8(data_ov007_02142984, r);
    v = data_ov007_021425ea[idx];
    if (v != 0xffff) {
        r = func_020850f8(v, 0, 0);
        func_0204acf4(data_ov007_02142984, data_ov007_02142984, r);
    }
    func_020e0d58(0x63, data_ov007_02142984);
}
