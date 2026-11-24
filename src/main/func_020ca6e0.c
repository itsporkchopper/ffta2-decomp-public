#include "types.h"
#pragma opt_propagation off
#pragma opt_common_subs off

extern u8 data_02131198[];
extern void HitRects_Init(void *);

void *func_020ca6e0(s32 n)
{
    u8 *b = data_02131198;
    s32 o = n * 0x144;
    HitRects_Init(b + o);
    return b + o;
}
