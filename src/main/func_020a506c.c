#include "types.h"
typedef struct { void *h; } G;
extern G data_0212f30c;
extern u8 *data_0212f290[];
extern char gItemIconPakReadOnePathFmt[];
extern s32 func_020a4ebc(u32 b);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void OS_SPrintf(void *buf, void *fmt, u32 n);
extern void *FileEntry_Open(void *buf);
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
    MI_CpuFill8(buf, 0, 0x40);
    OS_SPrintf(buf, gItemIconPakReadOnePathFmt, idx);
    g->h = FileEntry_Open(buf);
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
