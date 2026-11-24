#include "types.h"

typedef struct {
    void *f0;
    u8 p4[0x10];
    u32 f14;
} S;

extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u32 func_020ba044(void *u);
extern void func_020b9e78(S *s);

S *func_020ba108(S *s, void *u)
{
    if (s == 0 || u == 0) return 0;
    MI_CpuFill8(s, 0, 0x48);
    s->f0 = u;
    s->f14 |= func_020ba044(u);
    func_020b9e78(s);
    return s;
}
