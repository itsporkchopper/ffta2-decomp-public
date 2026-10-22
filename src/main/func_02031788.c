#include "types.h"
typedef struct { s32 x, y, z, w; } V4;
typedef struct { V4 r[4]; } M44;
typedef struct { u8 pad0[4]; u8 *p4; u8 pad1[0x24 - 8]; s32 f24; u8 pad2[0x110 - 0x28]; V4 v110; V4 v120; } O;
extern void func_ov000_01ffe980(V4 *a, V4 *b);
extern s32 func_ov000_01ffe8e8(V4 *a);
extern void func_ov000_01ffd224(void *a);
extern void func_ov000_01ffd29c(V4 *a, V4 *b);
extern void func_ov000_01ffe66c(M44 *out, V4 *a, V4 *b);
M44 func_02031788(O *o, V4 *b, V4 *a)
{
    V4 t;
    M44 m;
    if (o->f24 != 0) {
        t = *a;
        func_ov000_01ffe980(&t, b);
        if ((float)func_ov000_01ffe8e8(&t) > 0.001f) {
            o->v110 = t;
        }
    } else {
        o->v110.x = 0;
        o->v110.y = 0;
        o->v120.x = 0;
        o->v120.y = 0x1000;
        o->v120.z = 0;
        func_ov000_01ffd224(o->p4 + 0x2c);
        func_ov000_01ffd29c(&o->v120, &o->v120);
    }
    func_ov000_01ffe66c(&m, &o->v110, &o->v120);
    return m;
}
