#include "types.h"
typedef struct { u32 *p0; u8 pad4[0x18]; u32 f1c; u32 f20; u32 f24; u32 f28; u8 pad2c[0xc]; void (*f38)(u32); u32 f3c; u8 pad40[4]; u32 o44; u8 pad48[0x10c - 0x48]; u32 o10c; u8 pad110[4]; u32 f114; } G;
extern G data_02120b20;
extern void func_02009264(u32);
extern void func_02006768(u32);
extern void func_02006798(u32);
extern void func_020101f0(void);
extern void func_0201074c(void);
extern u32 func_02008b2c(void);
extern void func_02008b40(u32);
extern void func_02007324(void *);
extern void func_0200738c(void *);
extern void func_0200fe50(void);
void func_0200fea4(void) {
    void *p;
    void (*cb)(u32);
    u32 arg;
    u32 irq;
    BOOL more;
    func_02009264(data_02120b20.f28);
    p = &data_02120b20;
    more = ((((G *)p)->f24 -= 0x200) != 0) ? 1 : 0;
    ((G *)p)->f1c += 0x200;
    ((G *)p)->f20 += 0x200;
    if (more == 0) {
        func_02006768(0x80000);
        func_02006798(0x80000);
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
    } else {
        func_0200fe50();
    }
}
