#include "types.h"
typedef struct { u8 a, b, c, f3; u32 pad[4]; u32 e[16]; } S;
void EfxCommandResource_Init(S *o) {
    s32 i, n;
    o->a = 0;
    o->b = 0;
    o->c = 0;
    o->f3 = 0x10;
    n = o->f3;
    if (n == 0) n = 0x10;
    i = 0;
    goto cond;
body:
    o->e[i] = 0;
    i++;
cond:
    if (i < n) goto body;
}
