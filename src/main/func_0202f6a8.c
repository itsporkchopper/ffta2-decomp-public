#include "types.h"

typedef struct E { s32 id; s8 b; u8 fl : 1; u8 pad : 7; s16 cnt; } E;
typedef struct G { s32 f0, f4, f8; E e[0x20]; } G;
extern G *data_02128b80;

void func_0202f6a8(s32 id, s32 b)
{
    E *e = data_02128b80->e;
    s32 i = 0;
    goto c;
bd:
    if (e->id == id && e->b == b) {
        e->cnt++;
        return;
    }
    if (e->id == -1) {
        e->id = id;
        e->b = b;
        e->cnt = 1;
        e->fl = 0;
        return;
    }
    i++;
    e++;
c:
    if (i < 0x20) goto bd;
}
