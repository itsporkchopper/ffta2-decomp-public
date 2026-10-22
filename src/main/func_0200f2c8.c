#include "types.h"
typedef struct { u32 f0; } Obj;
typedef struct { u8 pad0[0x40]; u32 f40; Obj o44; u8 pad48[0x104 - 0x48]; Obj *f104; u32 f108; u8 pad10c[8]; u32 f114; } G;
extern G data_02120b20;
extern void func_02007414(Obj *, u32);
extern void func_0200738c(Obj *);
void func_0200f2c8(u32 a) {
    G *g = &data_02120b20;
    func_02007414(&g->o44, g->f108);
    g->f104 = &g->o44;
    g->f40 = a;
    g->f114 |= 8;
    func_0200738c(&g->o44);
}
