#include "types.h"
typedef struct { u16 n; u16 pad; u8 d[1]; } B;
extern s32 func_02042800(void *a, s32 b);
extern B *func_0204284c(void *a, s32 x);
extern s32 func_0203d054(void *c, u32 n);
extern void MI_UncompressLZ8(void *d, s32 n);
u32 func_0203d08c(void *c, void *a, s32 b, s32 *out, B **outb)
{
    B *p;
    s32 x = func_02042800(a, b);
    if (x == 0) return 0;
    p = func_0204284c(a, x);
    if (outb != 0) *outb = p;
    *out = func_0203d054(c, p->n);
    MI_UncompressLZ8(p->d, *out);
    return p->n;
}
