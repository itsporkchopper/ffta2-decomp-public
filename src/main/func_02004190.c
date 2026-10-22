#include "types.h"
extern u16 data_0211e8e4[];
extern void func_02003690(u32);
void func_02004190(s32 m) {
    data_0211e8e4[0] = ~m & (data_0211e8e4[0] | data_0211e8e4[10]);
    data_0211e8e4[10] = m;
    switch (m) {
    case 0:
        break;
    case 8:
        *(vu8 *)0x04000243 = 0x84;
        break;
    case 0x100:
        *(vu8 *)0x04000249 = 0x82;
        break;
    }
    func_02003690(data_0211e8e4[0]);
}
