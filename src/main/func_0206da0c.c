#include "types.h"
typedef struct { u8 pad : 3; u8 f : 1; } F;
extern u8 *func_020672ec(void);
extern u8 *func_0205d828(u8 *, u32);
u32 func_0206da0c(u32 a, u8 *out)
{
    u8 *r;
    r = func_0205d828(func_020672ec() + 0x9db8, a);
    *out = 0;
    if (r == 0) return 0;
    if (((F *)(func_020672ec() + 0xc465))->f) *out = 0x1f; else *out = 0;
    return *(u16 *)(r + 0xd8);
}
