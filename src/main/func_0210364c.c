#include "types.h"
typedef struct { u8 pad[0x10]; s16 x, y, z; u8 pad2[0x1a]; void *f30; void *f34; } E;
extern E *func_021032c4(void *o);
extern void func_02092234(void *a, void *b, void *c, s32 d, s32 e);
extern u8 *func_0201db30(s32 a, void *fn, s32 b, s32 c);
extern void func_0210337c(void *);
s32 func_0210364c(void *o, s32 a, s32 b)
{
    E *e = func_021032c4(o);
    u8 *t;
    if (e == 0) return 0;
    func_02092234(&e->x, &e->y, &e->z, a, b);
    t = func_0201db30(5, func_0210337c, 0x1000, 0xa9);
    e->f30 = t;
    *(void **)(t + 8) = e;
    e->f34 = o;
    return 1;
}
