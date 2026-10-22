#include "types.h"
typedef struct { u8 pad0[0x60]; u32 f60; } C;
extern C *data_0211bac8;
extern void func_0200fdf0(u32, u32);
u32 func_020101f0(void) {
    u32 v;
    vu32 *ctl = (vu32 *)0x40001a4;
    func_0200fdf0(0xb8000000, 0);
    v = (data_0211bac8->f60 & ~0x7000000) | 0xa7000000;
    *ctl = v & -0x2000;
    while ((*ctl & 0x800000) == 0) {
    }
    return *(vu32 *)0x4100010;
}
