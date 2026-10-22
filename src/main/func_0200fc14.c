#include "types.h"
typedef struct { u32 f0; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; } P;
typedef struct { P *f0; u8 pad4[0x38 - 4]; void (*f38)(u32); u32 f3c; u32 f40; u32 o44[0x30]; u32 f104; u32 f108; u32 f10c; u32 f110; u32 f114; u8 pad118[8]; u32 f120; } G;
extern G data_02120b20;
extern struct { u32 f0; u32 f4; } data_0211e9c8;
extern void func_02000b9c(u32);
extern u32 func_02008b2c(void);
extern void func_02008b40(u32);
extern void func_02008e98(void);
extern void func_020072d4(u32 *);
extern void func_02007324(u32 *);
extern void func_0200738c(u32 *);
extern void func_0200f534(void);
extern void func_0200f648(u32);
extern s32 func_020104dc(G *, u32, u32);
BOOL func_0200fc14(u32 a) {
    G *g = (G *)(u32)&data_02120b20;
    u32 s;
    u32 s2;
    u32 arg;
    void (*cb)(u32);
    func_02000b9c(0x02000bc4);
    if (a == 0) {
        func_02008e98();
    }
    func_0200f534();
    s = func_02008b2c();
    while (g->f114 & 4) {
        func_020072d4(&g->f10c);
    }
    g->f114 |= 4;
    g->f38 = 0;
    g->f3c = 0;
    func_02008b40(s);
    func_0200f648(a);
    data_02120b20.f104 = data_0211e9c8.f4;
    func_020104dc(g, 2, 1);
    g->f0->fc = 0;
    g->f0->f10 = (u32)&g->f120;
    g->f0->f14 = 1;
    func_020104dc(g, 6, 1);
    cb = g->f38;
    arg = g->f3c;
    s2 = func_02008b2c();
    g->f114 &= ~0x4c;
    func_02007324(&g->f10c);
    if (g->f114 & 0x10) {
        func_0200738c(g->o44);
    }
    func_02008b40(s2);
    if (cb != 0) {
        cb(arg);
    }
    return g->f0->f0 == 0;
}
