#include "types.h"
typedef struct { u8 p[0x4c]; } E;
typedef struct { u8 p0[0x3c]; u8 n; u8 m; u8 p1[0x3a]; E *e; } Q;
typedef struct { u8 p[0x28]; E *x; } R;
E *Scene3D_GetOrAllocateEnvironmentMotionState(Q *q, R *r)
{
    u32 n;
    E *e;
    if (r->x != 0) {
        return r->x;
    }
    n = q->n;
    if (n >= q->m) {
        return 0;
    }
    e = q->e;
    q->n = n + 1;
    return &e[n];
}
