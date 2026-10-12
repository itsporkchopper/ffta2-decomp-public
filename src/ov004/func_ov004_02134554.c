#include "types.h"

typedef struct { u32 a; u8 *p; u8 *q; } G;
extern G data_ov004_0213e0c8;

typedef struct { u8 *ptr[1]; } P;

BOOL func_ov004_02134554(s32 a, s32 b)
{
    u8 *base = data_ov004_0213e0c8.q + 0x114 + a * 0x118;
    u8 *e = ((u8 **)base)[b];
    if (e != 0 && *e != 0) {
        if (((s8 *)(base + b))[0x14] == 0) return 1;
    }
    return 0;
}
