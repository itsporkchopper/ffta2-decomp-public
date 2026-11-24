#include "types.h"

typedef struct U U;

extern u32 Unit_GetProperty(U *u, u32 n);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u16 func_020b99cc(U *u, u16 *arr, s32 kind);

static inline BOOL z6(U *u)
{
    return Unit_GetProperty(u, 6) == 0;
}

static inline BOOL tm(U *u, u32 m)
{
    return (Unit_GetProperty(u, 8) & m) != 0;
}

void func_020b9d28(u16 *out, U *u, u16 *arr)
{
    u32 r7;

    if (out != 0) MI_CpuFill8(out, 0, 0x10);
    if (z6(u)) return;
    if (tm(u, 0x20)) return;
    r7 = 0;
    if (tm(u, 0x20)) {
        if (tm(u, 0x1000)) r7 = 1;
    }
    if (r7) return;
    out[0] = func_020b99cc(u, arr, 0x21);
    out[1] = func_020b99cc(u, arr, 0x22);
    out[2] = func_020b99cc(u, arr, 0x23);
    out[3] = func_020b99cc(u, arr, 0x24);
    out[4] = func_020b99cc(u, arr, 0x5d);
    out[5] = func_020b99cc(u, arr, 0x5e);
    out[6] = func_020b99cc(u, arr, 0x75);
    out[7] = func_020b99cc(u, arr, 0x11);
}
