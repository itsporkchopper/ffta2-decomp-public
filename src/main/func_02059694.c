#include "types.h"
typedef struct { u8 p[0x2c]; u32 f2c; } A;
void func_02059694(A *a, s32 f)
{
    if (f) a->f2c |= 1; else a->f2c &= ~1;
}
