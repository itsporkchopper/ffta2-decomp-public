#include "types.h"

extern s32 func_0200781c(void *a, void **b, s32 c);
extern void DC_InvalidateRange(void *p, u32 n);
extern void func_020078c0(void *a, void *b, s32 c);
extern u8 data_ov013_0213f5c8[];

void *func_ov013_02136048(void)
{
    u16 *p;
    if (func_0200781c(data_ov013_0213f5c8, (void **)&p, 0) == 0) return 0;
    DC_InvalidateRange(p, 2);
    if (*p & 0x8000) return p;
    func_020078c0(data_ov013_0213f5c8, p, 1);
    return 0;
}
