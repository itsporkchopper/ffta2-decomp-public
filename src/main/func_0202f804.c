#include "types.h"

typedef struct E { s32 id; s8 b; u8 fl : 1; u8 pad : 7; s16 cnt; } E;
typedef struct G { s32 f0, f4, f8; E e[0x20]; } G;
extern G *data_02128b80;

u32 func_0202f804(s32 id, s32 b)
{
    E *e = data_02128b80->e;
    s32 i = 0;
    E *n;
    goto c;
bd:
    if (e->id == -1) return 1;
    if ((u8)e->id == id && e->b == b) {
        if (e->cnt == 0) {
            n = e + 1;
            goto c2;
        b2:
            e->id = n->id;
            e->b = n->b;
            e->cnt = n->cnt;
            if (e->id == -1) goto d2;
            i++;
            e++;
            n++;
        c2:
            if (i < 0x1f) goto b2;
        d2:
            e->id = -1;
            return 0;
        } else {
            e->fl = 1;
            return 1;
        }
    }
    i++;
    e++;
c:
    if (i < 0x20) goto bd;
    return 1;
}
