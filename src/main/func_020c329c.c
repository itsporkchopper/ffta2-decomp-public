#include "types.h"
extern s32 func_020635d0(u32 a, s32 b);
typedef struct { u32 u; u8 p[0x7a]; u16 h; } O;
s32 func_020c329c(O *o)
{
    if (func_020635d0(o->u, 0xa) != 0) return 1;
    if (func_020635d0(o->u, 0x1e) != 0 || func_020635d0(o->u, 0x1d) != 0) return 4;
    if (o->h != 0xff) return 0x20;
    return 8;
}
