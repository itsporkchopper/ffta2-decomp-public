#include "types.h"
typedef struct { u32 a, b, c, d; } V4;
typedef struct {
    u8 pad0[8]; void *p8; u8 pad1[0x40 - 0xc];
    V4 v40, v50, v60;
    u8 pad2[0x1d0 - 0x70]; u32 f1d0, f1d4;
} O;
extern void Mtx_SetCurrent(void *a);
extern void Mtx_TransformPoint(V4 *a, V4 *b);
void func_020316cc(O *o)
{
    V4 t;
    o->f1d4 = o->f1d0;
    if (o->p8 != 0) {
        t = o->v40;
        Mtx_SetCurrent(o->p8);
        Mtx_TransformPoint(&t, &t);
    } else {
        t = o->v40;
    }
    o->v60 = o->v50;
    o->v50 = t;
}
