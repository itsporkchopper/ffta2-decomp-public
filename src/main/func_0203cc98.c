#include "types.h"
typedef struct N { struct N *next; u8 pad[4]; s32 f8; u32 fc; void *f10; } N;
typedef struct { u8 pad[0x3dc4]; N *f3dc4; } C;
extern N *func_020415ec(N *l, N *n);
extern void func_0201f188(void *p);
extern void func_02009594(void *p, s32 v, s32 n);
static inline BOOL fl(u32 v)
{
    switch (v & 0x80000000) { default: return 1; case 0: return 0; }
}
void func_0203cc98(C *c)
{
    N *p = c->f3dc4;
    N *n;
    goto cond;
body:
    n = p->next;
    if (fl(p->fc) && p->f8 <= 0) {
        c->f3dc4 = func_020415ec(c->f3dc4, p);
        func_0201f188(p->f10);
        func_02009594(p, 0, 0x18);
    }
    p = n;
cond:
    if (p != 0) goto body;
}
