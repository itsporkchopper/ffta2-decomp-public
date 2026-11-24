#include "types.h"

extern void *func_020415ec(void *p, void *n);
extern void func_0203e100(void *g, void *n, s32 i);
extern void MI_CpuFill8(void *p, u32 v, u32 n);

typedef struct {
    u8 pad[0x5fa4];
    void *fa4;
} G;

typedef struct {
    u8 pad[8];
    s32 f8;
} N;

void func_0203e398(G *g, N *n)
{
    s32 i;
    n->f8 = n->f8 - 1;
    if (n->f8 > 0) return;
    g->fa4 = func_020415ec(g->fa4, n);
    i = 0;
    goto c;
b:
    func_0203e100(g, n, i);
    i++;
c:
    if (i < 4) goto b;
    MI_CpuFill8(n, 0, 0x154);
}
