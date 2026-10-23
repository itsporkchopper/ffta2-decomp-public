#include "types.h"

extern u8 data_02130fc8[];
extern struct { u32 pad; void *p; } data_02130f4c;
extern void func_02009594(void *p, s32 v, u32 n);
extern void *func_0201f134(s32 a, s32 b, s32 c, s32 d);

void func_020b1908(void)
{
    func_02009594(data_02130fc8, 0, 0xe4);
    data_02130f4c.p = func_0201f134(3, 0x1500, 2, 1);
    func_02009594(data_02130f4c.p, 0, 0x1500);
}
