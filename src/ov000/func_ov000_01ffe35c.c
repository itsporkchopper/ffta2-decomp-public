#include "types.h"

typedef struct { u64 s; u64 m; u64 a; } R;
extern R data_027e12d0;

s32 func_ov000_01ffe35c(s32 n)
{
    R *r = &data_027e12d0;
    u64 v;
    if (n == 0) return 0;
    r->s = r->m * r->s + r->a;
    v = r->s >> 32;
    return ((s32)(v >> 20) * n) >> 12;
}
