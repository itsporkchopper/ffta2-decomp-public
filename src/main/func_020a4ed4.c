#include "types.h"
typedef struct { void *f0; u32 f4; void *f8; u32 fc; } E;
typedef struct { u8 pad[0x10]; void *f10; } O;
extern E data_0212f2cc[];
extern u32 data_0212f290[];
extern char gItemIconPakAllocPathFmt[];
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void OS_SPrintf(void *buf, void *fmt, u32 n);
extern O *func_020a3f8c(void *name, u32 b, u32 c);
void func_020a4ed4(u32 idx, u32 b)
{
    u8 buf[0x40];
    E *e = &data_0212f2cc[idx];
    O *o;
    void *p;
    if (e->f0 != 0 || e->f8 != 0) return;
    MI_CpuFill8(buf, 0, 0x40);
    OS_SPrintf(buf, gItemIconPakAllocPathFmt, idx);
    o = func_020a3f8c(buf, b, 1);
    e->f0 = o;
    p = o->f10;
    e->f8 = p;
    e->f4 = data_0212f290[idx];
    e->fc = 1;

}