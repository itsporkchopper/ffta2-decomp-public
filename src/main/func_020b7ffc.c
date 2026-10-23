#include "types.h"

typedef struct { u32 a, b; } P2;

void func_020b7ffc(P2 *src, P2 *dst)
{
    dst->a = 0;
    dst->b = 0;
    dst->a = src->a;
    dst->b = src->b;
}
