#include "types.h"
typedef struct N { struct N *next; } N;
extern u8 *func_020672ec(void);
extern void *func_0205d820(N *n);
extern u32 func_020b4e18(void *e, s32 i);
extern s32 func_020b5980(void *e, s32 i);
extern s32 func_020635d0(void *e, s32 i);

static inline BOOL fl(void *e, u32 m)
{
    return (func_020b4e18(e, 8) & m) != 0;
}

#pragma opt_lifetimes off
#pragma opt_propagation off
s32 func_020d75b0(void **out, u32 m)
{
    volatile u32 m20;
    volatile u32 m2;
    u32 m1;
    u32 m10;
    u32 m8;
    u32 m4;
    void *e;
    N *p;
    s32 n;
    n = 0;
    p = *(N *volatile *)(func_020672ec() + 0xc358);
    m20 = m & 0x20;
    m2 = m & 2;
    m1 = m & 1;
    m10 = m & 0x10;
    m8 = m & 8;
    m4 = m & 4;
    goto c;
b:
    e = func_0205d820(p);
    if (fl(e, 0x20) && m4 == 0) goto nx;
    if (func_020b5980(e, 1) != 0 && m8 == 0) goto nx;
    if (func_020b5980(e, 2) != 0 && m10 == 0) goto nx;
    if (fl(e, 1) && m1 == 0) goto nx;
    if (!fl(e, 1) && m2 == 0) goto nx;
    if (func_020635d0(e, 0xe) != 0 && m20 == 0) goto nx;
    if (out != 0) {
        out[n] = e;
    }
    n++;
nx:
    p = p->next;
c:
    if (p != 0) goto b;
    return n;
}
