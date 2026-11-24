#include "types.h"
typedef struct { s32 a, b, c, d; } V;
typedef struct { u8 pad0[8]; void *f8; u8 pad1[0x34]; V f40; V f50; u8 pad2[0x26c - 0x60]; s32 f26c; } O;
extern void Vec3_AddTo(V *v, V *w);
extern void Mtx_SetCurrent(void);
extern void Mtx_TransformPoint(V *a, V *b);
void func_02031d54(O *o)
{
    V s = {0, 0, 0, 0};
    Vec3_AddTo(&s, (V *)((u8 *)o + 0x40));
    if (o->f8 != 0) {
        Mtx_SetCurrent();
        Mtx_TransformPoint(&s, &s);
    }
    o->f50 = s;
    o->f26c = 0x1000;
}
