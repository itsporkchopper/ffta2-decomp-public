#include "types.h"

typedef struct {
    u8 p0[0x810];
    u16 f10;
} B;

extern u32 MATH_CountPopulation(u32 x);

u32 WmGetSharedDataAddress(B *b, u32 v, u32 base, u32 n)
{
    u32 r;

    r = MATH_CountPopulation(v & ((1 << n) - 1));
    return base + b->f10 * r;
}
