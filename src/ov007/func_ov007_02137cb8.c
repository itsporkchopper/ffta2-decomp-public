#include "types.h"
extern u8 data_ov007_021428e4[];
u32 func_ov007_02137cb8(u32 a, u32 b)
{
    u8 n;
    u8 *row;
    u8 i;
    if (a >= 6) return 0;
    if (b >= 7) return 0;
    row = data_ov007_021428e4 + a * 10;
    i = 0;
    n = row[5];
    goto cond;
body:
    if (b == row[i + 6]) return i;
    i = (u8)(i + 1);
cond:
    if (i < n) goto body;
    return 0;
}
