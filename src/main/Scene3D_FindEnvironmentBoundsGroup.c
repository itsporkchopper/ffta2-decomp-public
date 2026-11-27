#include "types.h"
typedef struct { u8 id; u8 p[0xb]; } E;
typedef struct { u8 p0[0x3e]; u8 n; u8 p1[0x3d]; E *e; } Q;
E *Scene3D_FindEnvironmentBoundsGroup(Q *q, u32 id)
{
    s32 i;
    E *e;
    i = 0;
    e = q->e;
    goto c;
b:
    if (e->id == id) {
        return e;
    }
    i++;
    e++;
c:
    if (i < ((volatile Q *)q)->n) goto b;
    return 0;
}
