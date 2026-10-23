#include "types.h"
typedef struct { u8 pad[0x78]; u32 f0 : 2; u32 f : 1; } P;
extern P *func_020df1ac(s32);
extern s32 func_020deecc(P *);
s32 func_020e0cc0(s32 a)
{
    P *p = func_020df1ac(a);
    if (p == 0) return 0;
    if (p->f == 0) return 0;
    return func_020deecc(p);
}
