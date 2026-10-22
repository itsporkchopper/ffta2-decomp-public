#include "types.h"
extern u16 data_0211e8e4[];
extern void func_02003690(u32);
void func_02003c28(s32 m) {
    data_0211e8e4[0] = ~m & (data_0211e8e4[0] | data_0211e8e4[8]);
    data_0211e8e4[8] = m;
    switch (m) {
    case 0x20:
        *(vu32 *)0x04000000 |= 0x80000000;
        *(vu8 *)0x04000245 = 0x85;
        break;
    case 0x40:
        *(vu32 *)0x04000000 |= 0x80000000;
        *(vu8 *)0x04000246 = 0x85;
        break;
    case 0:
        *(vu32 *)0x04000000 &= ~0x80000000;
        break;
    }
    func_02003690(data_0211e8e4[0]);
}
