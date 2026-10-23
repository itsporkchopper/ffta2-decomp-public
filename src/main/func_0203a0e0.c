#include "types.h"
typedef struct { u8 a, b, c, f3; u32 pad[4]; u8 *e[16]; } S;
extern void func_0203a1ec(S *, s32);
void func_0203a0e0(S *o, s32 v) {
    s32 i, n;
    s32 z;
    o->f3 = 0x10;
    n = o->f3;
    i = 0;
    if (n == 0) n = 0x10;
    z = i;
    goto cond;
body:
    if (o->e[i] != 0) {
        func_0203a1ec(o, *o->e[i]);
        o->e[i] = (u8 *)z;
    }
    i++;
cond:
    if (i < n) goto body;
    o->a = v;
    o->b = 0;
    o->c = 0;
}
