#include "types.h"

typedef struct {
    u8 pad0[4];
    vu32 f4;
    u32 f8;
} T;

extern T data_02120a0c;
extern s32 func_0200e008(void);
extern void func_0200e610(u32);
extern void func_0200e86c(u32, u32, u32, u32);

u32 func_0200e238(u32 a, u32 b)
{
    if (func_0200e008() == 0) {
        return 1;
    }
    data_02120a0c.f4 = 0;
    func_0200e610(0x3006000);
    while (data_02120a0c.f4 == 0) {
    }
    data_02120a0c.f4 = 0;
    data_02120a0c.f8 = 0;
    func_0200e86c(0, 2, 0, 1);
    func_0200e610((a & 0xff) | 0x6100 | 0x2000000);
    func_0200e610(0x1010000 | (u16)b);
    return 0;
}
