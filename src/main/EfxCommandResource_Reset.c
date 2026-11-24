#include "types.h"
typedef struct { u8 a, b, c, f3; u32 pad[4]; u8 *e[16]; } S;
extern void EfxCommandResource_ReleaseEntry(S *, s32);
void EfxCommandResource_Reset(S *o, s32 v) {
    s32 z;
    s32 i, n;
    o->f3 = 0x10;
    n = o->f3;
    if (n == 0) n = 0x10;
    i = 0;
    z = i;
    goto cond;
body:
    if (o->e[i] != 0) {
        EfxCommandResource_ReleaseEntry(o, *o->e[i]);
        o->e[i] = (u8 *)z;
    }
    i++;
cond:
    if (i < n) goto body;
    o->a = v;
    o->b = 0;
    o->c = 0;
}
