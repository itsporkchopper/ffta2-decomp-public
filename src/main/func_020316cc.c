#include "types.h"
typedef struct { u32 a, b, c, d; } V4;
typedef struct {
    u8 pad0[8]; void *p8; u8 pad1[0x40 - 0xc];
    V4 v40, v50, v60;
    u8 pad2[0x1d0 - 0x70]; u32 f1d0, f1d4;
} O;
extern void func_ov000_01ffd224(void *a);
extern void func_ov000_01ffd29c(V4 *a, V4 *b);
void func_020316cc(O *o)
{
    V4 t;
    o->f1d4 = o->f1d0;
    if (o->p8 != 0) {
        t = o->v40;
        func_ov000_01ffd224(o->p8);
        func_ov000_01ffd29c(&t, &t);
    } else {
        t = o->v40;
    }
    o->v60 = o->v50;
    o->v50 = t;
}
