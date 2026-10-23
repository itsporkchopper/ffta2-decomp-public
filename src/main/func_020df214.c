#include "types.h"

typedef struct Obj {
    u8 pad0[0x86];
    s8 f86;
} Obj;

typedef struct Gl {
    u8 pad[0x14];
    u8 *f14;
} Gl;

extern Gl data_02131644;
extern s32 func_020dea24(Obj *o);

Obj *func_020df214(s32 a, u32 b)
{
    s32 i;
    Obj *o;
    u32 t;

    if (data_02131644.f14 == 0) return 0;
    i = 0;
    t = (u16)(b + 0x22 + 0xdc00);
    goto cond;
body:
    o = ((Obj **)(data_02131644.f14 + 0x8c))[i];
    if (t <= 1) {
        if (i != 2) goto next;
    } else {
        if (o->f86 != a) goto next;
    }
    if (func_020dea24(o) == 0) return o;
next:
    i++;
cond:
    if (i < 6) goto body;
    return 0;
}
