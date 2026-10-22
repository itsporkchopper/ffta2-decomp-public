#include "types.h"
typedef struct { void (*f0)(void *); } H;
typedef struct { u32 *p0; u8 pad4[0x34]; void (*f38)(u32); u32 f3c; u8 pad40[4]; u32 o44; u8 pad48[0x10c - 0x48]; u32 o10c; u8 pad110[4]; u32 f114; } G;
extern G data_02120b20;
extern H data_02121160;
extern s32 func_0200fd64(void *);
extern void func_020101f0(void);
extern void func_0201074c(void);
extern u32 func_02008b2c(void);
extern void func_02008b40(u32);
extern void func_02007324(void *);
extern void func_0200738c(void *);
void func_0201024c(void) {
    void *p;
    void (*cb)(u32);
    u32 arg;
    u32 irq;
    p = &data_02121160;
    if (func_0200fd64(p) != 0) {
        ((H *)p)->f0(p);
    }
    p = &data_02120b20;
    func_020101f0();
    func_0201074c();
    *((G *)p)->p0 = 0;
    cb = ((G *)p)->f38;
    arg = ((G *)p)->f3c;
    irq = func_02008b2c();
    ((G *)p)->f114 &= ~0x4c;
    func_02007324(&((G *)p)->o10c);
    if (((G *)p)->f114 & 0x10) {
        func_0200738c(&((G *)p)->o44);
    }
    func_02008b40(irq);
    if (cb != 0) {
        cb(arg);
    }
}
