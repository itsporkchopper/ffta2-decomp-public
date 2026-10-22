#include "types.h"
extern u16 data_0211e8e4[];
extern void func_02003690(u32);
void func_02004200(s32 m) {
    data_0211e8e4[0] = ~m & (data_0211e8e4[0] | data_0211e8e4[11]);
    data_0211e8e4[11] = m;
    if (m != 0) {
        if (m == 0x80) {
            *(vu32 *)0x04001000 |= 0x40000000;
            *(vu8 *)0x04000248 = 0x82;
        }
    } else {
        *(vu32 *)0x04001000 &= ~0x40000000;
    }
    func_02003690(data_0211e8e4[0]);
}
