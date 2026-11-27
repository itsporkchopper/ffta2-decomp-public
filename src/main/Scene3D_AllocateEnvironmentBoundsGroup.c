#include "types.h"
typedef struct { u8 id; u8 p; s16 h; u8 r[8]; } E;
typedef struct { u8 p0[0x3e]; u8 n; u8 m; u8 p1[0x3c]; E *e; } Q;
E *Scene3D_AllocateEnvironmentBoundsGroup(Q *q, u8 id)
{
    E *e;
    if (q->n >= q->m) {
        return 0;
    }
    e = &q->e[q->n];
    e->id = id;
    e->h = 1;
    q->n = q->n + 1;
    return e;
}
