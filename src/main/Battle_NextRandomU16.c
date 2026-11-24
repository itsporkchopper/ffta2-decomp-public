#include "types.h"
extern u8 *Battle_GetContext(void);
extern u32 Rand_NextU32(s32 a);
typedef struct { u32 seed, mul, add; } L;
u16 Battle_NextRandomU16(void)
{
    L *l;
    if (Battle_GetContext() == 0) return Rand_NextU32(0);
    l = (L *)(Battle_GetContext() + 0xc944);
    l->seed = l->mul * l->seed + l->add;
    return l->seed >> 16;
}
