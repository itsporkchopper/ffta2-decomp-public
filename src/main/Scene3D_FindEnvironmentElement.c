#include "types.h"
typedef struct { u8 id; u8 p[0x2b]; } E;
typedef struct { u8 p0[0x3a]; u8 n; u8 p1[0x39]; E *e; } Q;

E *Scene3D_FindEnvironmentElement(Q *q, u32 id)
{
    s32 i;
    E *e;
    i = 0;
    e = q->e;
    goto c;
b:
    if (e->id == id) { return e; }
    i++;
    e++;
c:
    if (i < ((volatile Q *)q)->n) goto b;
    return 0;
}
