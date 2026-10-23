#include "types.h"
typedef struct { u8 pad[0x10]; u32 f10; u8 pad2[7]; u8 pad3 : 6; u8 f : 1; } N;
extern N *func_0207b998(u32 a);
extern N *func_0207b9a0(u32 a, N *n);
s32 func_0207620c(u32 a, u32 b)
{
    s32 f = 0;
    N *n = func_0207b998(a);
    goto cond;
body:
    if (f == 0 && n->f10 == b) return 1;
    if (n->f) f = 1; else f = 0;
    n = func_0207b9a0(a, n);
cond:
    if (n != 0) goto body;
    return 0;
}
