#include "types.h"
typedef struct { u8 pad[0x26ad]; u8 f : 1; } A;
extern u32 func_020426f0(void);
BOOL func_02057e00(A *o)
{
    if (o->f) return func_020426f0() < 0x14000;
    return 0;
}
