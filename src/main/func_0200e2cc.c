#include "types.h"

typedef struct {
    u8 pad0[0x1c];
    u32 f1c;
    u32 f20;
} T;

extern T data_02120a0c;
extern s32 func_0200e008(void);
extern void func_0200e610(u32);

u32 func_0200e2cc(u32 a, u32 b, u32 c)
{
    if (func_0200e008() == 0) {
        return 1;
    }
    data_02120a0c.f1c = b;
    data_02120a0c.f20 = c;
    func_0200e610(((a >> 16) & 0xff) | 0x6300 | 0x2000000);
    func_0200e610(0x1010000 | (u16)a);
    return 0;
}
