#include "types.h"

typedef struct {
    u64 state;
    u64 multiplier;
    u64 increment;
    u8 tailStorage[4];
} RandState;

RandState gRngState = {0};

void Rand_Init(void)
{
    RandState *rng = &gRngState;
    rng->state = *(u32 *)0x027ffc3c;
    rng->multiplier = 0x5d588b656c078965ULL;
    rng->increment = 0x269ec3;
}

u32 Rand_NextU32(void)
{
    gRngState.state = gRngState.multiplier * gRngState.state + gRngState.increment;
    return gRngState.state >> 32;
}
