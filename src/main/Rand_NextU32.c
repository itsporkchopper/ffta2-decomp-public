#include "types.h"

typedef struct {
    u64 s, m, a;
} R;
extern R gRngState;

u32 Rand_NextU32(void)
{
    gRngState.s = gRngState.m * gRngState.s + gRngState.a;
    return gRngState.s >> 32;
}
