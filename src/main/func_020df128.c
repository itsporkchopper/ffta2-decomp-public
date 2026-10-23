#include "types.h"

typedef struct Obj {
    u8 pad0[0x7c];
    s32 f7c;
    u8 pad80;
    u8 f81;
    u8 pad82[4];
    s8 f86;
} Obj;

typedef struct Gl {
    u8 pad[0x14];
    u8 *f14;
} Gl;

extern Gl data_02131644;
extern s32 func_020dea24(Obj *o);

Obj *func_020df128(s32 a, u32 b)
{
    s32 i;
    Obj *o;

    if (data_02131644.f14 == 0) return 0;
    if (b >= 3) return 0;
    i = 0;
    goto cond;
body:
    o = ((Obj **)(data_02131644.f14 + 0x8c))[i];
    if (o->f86 == a) {
        if (func_020dea24(o) != 0) {
            if (o->f81 == b) return o;
        }
    }
    i++;
cond:
    if (i < 6) goto body;
    return 0;
}
