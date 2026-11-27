#include "types.h"
typedef struct { u8 id; u8 p; s16 h; u8 r[8]; } E;
typedef struct { u8 p0[0x3e]; u8 n; u8 p1[0x3d]; E *e; } Q;
extern void MI_CpuCopy8(void *, void *, u32);
void Scene3D_SortEnvironmentGroups(Q *q)
{
    E tmp;
    s32 i;
    s32 j;
    E *a;
    E *b;
    i = 0;
    goto oc;
ob:
    a = q->e;
    j = 0;
    b = a + 1;
    goto ic;
ib:
    if (a->h > b->h) {
        MI_CpuCopy8(a, &tmp, 0xc);
        MI_CpuCopy8(b, a, 0xc);
        MI_CpuCopy8(&tmp, b, 0xc);
    }
    j++;
    a++;
    b++;
ic:
    if (j < q->n - i - 1) goto ib;
    i++;
oc:
    if (i < q->n - 1) goto ob;
}
