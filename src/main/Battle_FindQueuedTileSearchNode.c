#include "types.h"
typedef struct { u8 a; u8 b; u8 pad[2]; s16 id; u8 pad2[2]; } E;
typedef struct { u8 pad[4]; E e[256]; } T;
s32 Battle_FindQueuedTileSearchNode(T *t, s32 i, s32 a, s32 b)
{
    s32 n = 0;
    E *e;
    goto cond;
body:
    if (i >= 0x100) i = 0;
    e = &t->e[i];
    if (e->id == 0xffff) goto fail;
    if (e->a == a && e->b == b) return (s32)e;
    i++;
    n++;
cond:
    if (n < 0x100) goto body;
fail:
    return 0;
}
