#include "types.h"
typedef struct { void *h; } G;
extern G data_0212f30c;
extern u8 *data_0212f290[];
extern char data_0211d264[];
extern s32 func_020a4ebc(u32 b);
extern void func_02009594(void *p, u32 v, u32 n);
extern void func_02006be8(void *buf, void *fmt, u32 n);
extern void *func_0201fe38(void *buf);
extern void func_0201ff84(void *h, u32 a, u32 off, u32 n);
#pragma opt_propagation off
u32 func_020a506c(u32 a, u32 b)
{
    u8 buf[0x40];
    G *g = &data_0212f30c;
    s32 idx;
    s32 t;
    if (g->h != 0) return 0;
    idx = func_020a4ebc(b);
    func_02009594(buf, 0, 0x40);
    func_02006be8(buf, data_0211d264, idx);
    g->h = func_0201fe38(buf);
    goto cond;
body:
    b = (u16)(b - 0x100);
cond:
    if (b >= 0x100) goto body;
    t = (data_0212f290[idx] + ((s32)b >> 1))[4];
    if (b & 1) idx = (t >> 4) & 3;
    else idx = t & 3;
    func_0201ff84(g->h, a, b << 7, 0x80);
    return idx;
}
