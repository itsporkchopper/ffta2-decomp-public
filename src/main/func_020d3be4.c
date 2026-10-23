#include "types.h"
typedef struct { u32 *a; u32 b; } Q;
void func_020d3be4(Q *q, u32 *p)
{
    q->a = p;
    q->b = *p;
}
