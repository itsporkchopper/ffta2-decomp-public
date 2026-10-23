#include "types.h"
#pragma opt_propagation off

typedef struct { u32 a; u32 b; u8 *p; } G;
extern G data_ov004_0213e0c8;
extern void func_020a4698(u32, int, int, s16, s16, int, int, int);

void func_ov004_02138430(int a, int b, u8 *c, int d, int e, int f, int g)
{
    int t, off; s16 y; int gg;
    if (a == 0 || b == 0) return;
    t = a * e;
    y = d - 0x15;
    gg = g;
    off = *(int *)(data_ov004_0213e0c8.p + 0x9a4) - 13 + t / 100;
    func_020a4698(*(u32 *)(data_ov004_0213e0c8.p + 0x30), 0, 0, off - 3, y, gg, 0, *(int *)(c + 0x44));
    func_020a4698(*(u32 *)(data_ov004_0213e0c8.p + 0x30), b, 0, off + 1, d - 0xe, gg, 0, *(int *)(c + 0x44));
}