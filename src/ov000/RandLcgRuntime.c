#include "types.h"

typedef struct {
    u64 state;
    u64 multiplier;
    u64 increment;
} RandLcgState;

extern RandLcgState gRandLcgState;

void Rand_SeedLcg(s32 seed)
{
    gRandLcgState.state = (s64)seed;
    gRandLcgState.multiplier = 0x5d588b656c078965ULL;
    gRandLcgState.increment = 0x269ec3;
}

s32 Rand_NextBelowForEffects(s32 n)
{
    RandLcgState *r;
    u64 s;
    u64 x;
    if (n == 0) return 0;
    r = &gRandLcgState;
    s = r->multiplier * r->state + r->increment;
    x = s >> 32;
    r->state = s;
    return ((s32)((x << 12) >> 32) * n) >> 12;
}

s32 Rand_NextBelow(s32 n)
{
    RandLcgState *r;
    u64 s;
    u64 x;
    if (n == 0) return 0;
    r = &gRandLcgState;
    s = r->multiplier * r->state + r->increment;
    x = s >> 32;
    r->state = s;
    return ((s32)((x << 12) >> 32) * n) >> 12;
}
