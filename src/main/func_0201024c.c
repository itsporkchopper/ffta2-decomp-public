#include "types.h"
typedef struct { u32 f0; } Obj;
typedef struct { u32 *p0; u8 pad4[0x34]; void (*f38)(u32); u32 f3c; u8 pad40[4]; Obj o44; u8 pad48[0x10c - 0x48]; Obj o10c; u8 pad110[4]; u32 f114; } G;
typedef struct { void (*f0)(void *); } H;
extern G data_02120b20;
extern H data_02121160;
extern s32 func_0200fd64(void *);
extern void func_020101f0(void);
extern void func_0201074c(void);
extern u32 func_02008b2c(void);
extern void func_02008b40(u32);
extern void func_02007324(void *);
extern void func_0200738c(Obj *);
void func_0201024c(void) {
    G *g;
    void (*cb)(u32);
    u32 arg;
    u32 irq;
    if (func_0200fd64(&data_02121160) != 0) {
        data_02121160.f0(&data_02121160);
    }
    g = &data_02120b20;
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
