#include "types.h"

typedef struct { u8 pad0[0x1c]; u32 f1c; } S;

u16 func_0207c0d0(S *s)
{
    return s->f1c;
}
