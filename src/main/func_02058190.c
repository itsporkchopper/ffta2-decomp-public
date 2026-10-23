#include "types.h"

typedef struct { u8 pad[0x144]; u32 f144; } I;
typedef struct N { u8 pad[0x10]; I *p10; } N;
typedef struct S { struct S *next; u8 pad[0x74]; N *f78; N *f7c; } S;
typedef struct { u8 pad[0x2000]; u8 pad2[0x5a0]; S *f5a0; } W;

extern N *func_02058160(N *, u32);

u32 func_02058190(W *w, u32 v)
{
    S *s = w->f5a0;
    N *n;
    for (; s != 0; s = s->next) {
        n = func_02058160(s->f78, v);
        if (n != 0 && (n->p10->f144 & 0x100000)) return n;
        n = func_02058160(s->f7c, v);
        if (n != 0 && (n->p10->f144 & 0x100000)) return n;
    }
    return 0;
}
