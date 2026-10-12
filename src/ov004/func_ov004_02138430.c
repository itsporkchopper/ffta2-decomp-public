#include "types.h"

typedef struct { u32 a; u32 b; u8 *p; } G;
extern G data_ov004_0213e0c8;
extern void func_020a4698(u32, int, int, s16, s16, int, int, int);

void func_ov004_02138430(int a, int b, u8 *c, int d, int e, int f, int g)
{
    int off;
    s16 y;
    if (a == 0 || b == 0) return;
    y = d - 0x15;
    off = *(int *)(data_ov004_0213e0c8.p + 0x9a4) - 13 + (a * e) / 100;
    func_020a4698(*(u32 *)(data_ov004_0213e0c8.p + 0x30), 0, 0, off - 3, y, g, 0, *(int *)(c + 0x44));
    func_020a4698(*(u32 *)(data_ov004_0213e0c8.p + 0x30), b, 0, off + 1, d - 0xe, g, 0, *(int *)(c + 0x44));
}
