#include "types.h"
typedef struct { u32 f0; } Obj;
typedef struct { u32 *p0; u8 pad4[0x18]; u32 f1c; u32 f20; u32 f24; u32 f28; u8 pad2c[0xc]; void (*f38)(u32); u32 f3c; u8 pad40[4]; Obj o44; u8 pad48[0x104 - 0x48]; Obj *f104; u32 f108; u8 pad10c[8]; u32 f114; } G;
extern G data_02120b20;
extern void func_02009264(u32);
extern void func_02006768(u32);
extern void func_02006798(u32);
extern void func_020101f0(void);
extern void func_0201074c(void);
extern u32 func_02008b2c(void);
extern void func_02008b40(u32);
extern void func_02007324(void *);
extern void func_0200738c(Obj *);
extern void func_0200fe50(void);
static inline void finish(void) {
    G *g = &data_02120b20;
    void (*cb)(u32);
    u32 arg;
    u32 irq;
    func_020101f0();
    func_0201074c();
    *g->p0 = 0;
    cb = g->f38;
    arg = g->f3c;
    irq = func_02008b2c();
    g->f114 &= ~0x4c;
    func_02007324((u8 *)g + 0x10c);
    if (g->f114 & 0x10) {
        func_0200738c(&g->o44);
    }
    func_02008b40(irq);
    if (cb != 0) {
        cb(arg);
    }
}
void func_0200fea4(void) {
    G *g;
    u32 f24;
    func_02009264(data_02120b20.f28);
    g = &data_02120b20;
    f24 = g->f24 - 0x200;
    g->f24 = f24;
    g->f1c += 0x200;
    g->f20 += 0x200;
    if (f24 == 0) {
        func_02006768(0x80000);
        func_02006798(0x80000);
        finish();
    } else {
        func_0200fe50();
    }
}
