#include "types.h"
typedef struct Q Q;
typedef struct { u8 pad0[8]; Q *q; u32 flags; u8 pad10[0x1c]; u32 f2c; u32 f30; u32 f34; u32 f38; } O;
struct Q { u8 pad[0x48]; void (*fn48)(Q *, u32); void (*fn4c)(Q *, u32); };
void func_0200b16c(O *o) {
    Q *q = o->q;
    o->f2c = o->f2c + o->f38;
    q->fn48(q, o->f30);
}
