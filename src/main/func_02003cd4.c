#include "types.h"
extern u16 data_0211e8e4[];
extern void func_02003690(u32);
void func_02003cd4(s32 m) {
    data_0211e8e4[0] = ~m & (data_0211e8e4[0] | data_0211e8e4[4]);
    data_0211e8e4[4] = m;
    if (m == 0) {
        *(vu16 *)0x04000060 &= 0xcffe;
    } else {
        *(vu16 *)0x04000060 = (*(vu16 *)0x04000060 & ~0x3000) | 1;
        switch (m) {
        case 0:
            break;
        case 5:
            *(vu8 *)0x04000240 = 0x83;
            *(vu8 *)0x04000242 = 0x8b;
            break;
        case 9:
            *(vu8 *)0x04000240 = 0x83;
            *(vu8 *)0x04000243 = 0x8b;
            break;
        case 10:
            *(vu8 *)0x04000241 = 0x83;
            *(vu8 *)0x04000243 = 0x8b;
            break;
        case 11:
            *(vu8 *)0x04000240 = 0x83;
            *(vu8 *)0x04000241 = 0x8b;
            *(vu8 *)0x04000243 = 0x93;
            break;
        case 13:
            *(vu8 *)0x04000240 = 0x83;
            *(vu8 *)0x04000242 = 0x8b;
            *(vu8 *)0x04000243 = 0x93;
            break;
        case 8:
            *(vu8 *)0x04000243 = 0x83;
            break;
        case 12:
            *(vu8 *)0x04000243 = 0x8b;
        case 4:
            *(vu8 *)0x04000242 = 0x83;
            break;
        case 14:
            *(vu8 *)0x04000243 = 0x93;
        case 6:
            *(vu8 *)0x04000242 = 0x8b;
        case 2:
            *(vu8 *)0x04000241 = 0x83;
            break;
        case 15:
            *(vu8 *)0x04000243 = 0x9b;
        case 7:
            *(vu8 *)0x04000242 = 0x93;
        case 3:
            *(vu8 *)0x04000241 = 0x8b;
        case 1:
            *(vu8 *)0x04000240 = 0x83;
            break;
        }
    }
    func_02003690(data_0211e8e4[0]);
}
