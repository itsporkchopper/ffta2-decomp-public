#include "types.h"

typedef struct { u32 a; u8 *p; u8 *q; } G;
extern G data_ov004_0213e0c8;

u32 func_ov004_0213459c(s32 a, s32 b)
{
    u8 *base = data_ov004_0213e0c8.q + 0x114 + a * 0x118;
    u8 *e = ((u8 **)base)[b];
    if (e != 0 && *e != 0) {
        if (((s8 *)(base + b))[0x14] == 0) return *e;
    }
    return 0;
}
