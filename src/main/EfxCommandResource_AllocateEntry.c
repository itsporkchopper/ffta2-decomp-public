#include "types.h"
typedef struct { u8 a, b; } E;
typedef struct { u8 f0, f1, f2, f3; u32 pad[4]; E *e[1]; } S;
extern void Mem_FreeAny(E *);
extern E *Mem_AllocByCategory(s32, s32);
E *EfxCommandResource_AllocateEntry(S *s, s32 idx, u8 b, s32 c) {
    E *e;
    s32 n;
    if (idx != 0) {
        if (s->e[idx] != 0) {
            Mem_FreeAny(s->e[idx]);
            s->e[idx] = 0;
        }
        goto make;
    }
    n = s->f3;
    idx = 0;
    if (n == 0) n = 0x10;
    goto cond;
body:
    if (s->e[idx] != 0) goto next;
make:
    e = Mem_AllocByCategory(c, 0);
    if (e == 0) return 0;
    e->b = b;
    e->a = idx;
    s->e[idx] = e;
    return e;
next:
    idx++;
cond:
    if (idx < n) goto body;
    return 0;
}
