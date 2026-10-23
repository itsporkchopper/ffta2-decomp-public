#include "types.h"

typedef struct {
    u8 p0[0xc];
    u16 fc;
} U;

extern u32 func_020b4e18(U *u, u32 n);
extern void func_02009594(void *p, u32 v, u32 n);

static inline BOOL tm40(U *u)
{
    return (func_020b4e18(u, 8) & 0x40) != 0;
}

void func_020b998c(U *u)
{
    u32 n;

    if (u == 0) return;
    n = 0x11c;
    if (tm40(u)) n = 0x14;
    func_02009594(u, 0, n);
}
