#include "types.h"
extern u16 data_0211e8e4[];
extern void func_02003690(u32);
void func_020040e8(s32 m) {
    data_0211e8e4[0] = ~m & (data_0211e8e4[0] | data_0211e8e4[9]);
    data_0211e8e4[9] = m;
    switch (m) {
    case 0:
        break;
    case 4:
        *(vu8 *)0x04000242 = 0x84;
        break;
    case 0x180:
        *(vu8 *)0x04000249 = 0x81;
    case 0x80:
        *(vu8 *)0x04000248 = 0x81;
        break;
    }
    func_02003690(data_0211e8e4[0]);
}
