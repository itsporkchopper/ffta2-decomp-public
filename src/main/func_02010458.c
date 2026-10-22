#include "types.h"
typedef struct { u32 f0; } Obj;
typedef struct { u8 pad0[0x104]; Obj *f104; u32 f108; u8 pad10c[8]; u32 f114; } G;
extern G data_02120b20;
extern void func_0200738c(Obj *);
void func_02010458(u32 a, u32 b, u32 c) {
    G *g;
    u32 f;
    Obj *o;
    if (a != 0xb) return;
    if (c == 0) return;
    g = &data_02120b20;
    f = g->f114;
    o = g->f104;
    g->f114 = f & ~0x20;
    func_0200738c(o);
}
