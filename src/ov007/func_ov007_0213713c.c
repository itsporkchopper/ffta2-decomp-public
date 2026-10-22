#pragma opt_strength_reduction off
#include "types.h"
typedef struct { u32 pad[2]; u32 pad2 : 22; u32 f : 1; } B;
typedef struct { u8 n; u8 pad; u16 ids[1]; } L;
typedef struct { u32 v; L *l; } E;
typedef struct { E e[3]; } R;
extern B *func_020b1888(void *p, u32 i);
extern R data_ov007_021423e0[];
void func_ov007_0213713c(void *p, u32 idx)
{
    E *e;
    s32 i;
    s32 j;
    R *r;
    r = data_ov007_021423e0 + idx;
    i = 0;
    goto c1;
b1:
    j = 0;
    e = &r->e[i];
    goto c2;
b2:
    {
        B *b = func_020b1888(p, e->l->ids[j]);
        if (e->l->ids[j] == 6) {
            b->f = 0;
        } else {
            b->f = r->e[i].v;
        }
        j++;
    }
c2:
    if (j < e->l->n) goto b2;
    i++;
c1:
    if (i < 3) goto b1;
}
