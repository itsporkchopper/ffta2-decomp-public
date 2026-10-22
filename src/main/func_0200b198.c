#include "types.h"
typedef struct Q Q;
typedef struct { u8 pad0[8]; Q *q; u32 flags; u8 pad10[0x1c]; u32 f2c; u32 f30; u32 f34; u32 f38; } O;
struct Q { u8 pad[0x48]; void (*fn48)(Q *, u32, u32, u32); void (*fn4c)(Q *, u32, u32, u32); };
void func_0200b198(O *o) {
    Q *q = o->q;
    u32 a = o->f30;
    u32 pos = o->f2c;
    u32 n = o->f38;
    o->f2c = pos + n;
    q->fn4c(q, a, pos, n);
}
