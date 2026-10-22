#include "types.h"
extern u16 data_0211e8e4[];
extern void func_02003690(u32);
void func_02003b28(s32 m) {
    data_0211e8e4[0] = ~m & (data_0211e8e4[0] | data_0211e8e4[7]);
    data_0211e8e4[7] = m;
    switch (m) {
    case 0x10:
        *(vu32 *)0x04000000 |= 0x40000000;
        *(vu8 *)0x04000244 = 0x84;
        break;
    case 0x40:
        *(vu32 *)0x04000000 |= 0x40000000;
        *(vu8 *)0x04000246 = 0x8c;
        break;
    case 0x60:
        *(vu8 *)0x04000246 = 0x8c;
    case 0x20:
        *(vu8 *)0x04000245 = 0x84;
        *(vu32 *)0x04000000 |= 0x40000000;
        break;
    case 0:
        *(vu32 *)0x04000000 &= ~0x40000000;
        break;
    }
    func_02003690(data_0211e8e4[0]);
}
