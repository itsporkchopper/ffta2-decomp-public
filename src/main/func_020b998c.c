#include "types.h"

typedef struct {
    u8 p0[0xc];
    u16 fc;
} U;

extern u32 Unit_GetProperty(U *u, u32 n);
extern void MI_CpuFill8(void *p, u32 v, u32 n);

static inline BOOL tm40(U *u)
{
    return (Unit_GetProperty(u, 8) & 0x40) != 0;
}

void func_020b998c(U *u)
{
    u32 n;

    if (u == 0) return;
    n = 0x11c;
    if (tm40(u)) n = 0x14;
    MI_CpuFill8(u, 0, n);
}
