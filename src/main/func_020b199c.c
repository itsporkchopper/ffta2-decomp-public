#include "types.h"
typedef struct { u32 a[28]; u32 b[28]; u32 n; } G;
extern G data_02130fc8;
void func_020b199c(u32 v)
{
    s32 i = 0; G *g = &data_02130fc8; s32 z1 = 0; s32 z2 = 0;
    goto cond;
body:
    if (g->a[i] != 0 && v == g->a[i]) {
        g->a[i] = z1;
        g->n--;
    }
    if (g->b[i] != 0 && v == g->b[i]) {
        g->b[i] = z2;
    }
    i++;
cond:
    if (i < 0x1c) goto body;
}
