#include "types.h"
extern u16 gGXState[];
extern void func_02003690(u32);
void func_02003f94(s32 m) {
    gGXState[0] = ~m & (gGXState[0] | gGXState[6]);
    gGXState[6] = m;
    switch (m) {
    case 3:
        *(vu8 *)0x04000240 = 0x93;
    case 2:
        *(vu8 *)0x04000241 = 0x9b;
        *(vu16 *)0x04000060 |= 0x4000;
        break;
    case 12:
        *(vu8 *)0x04000242 = 0x93;
    case 8:
        *(vu8 *)0x04000243 = 0x9b;
        *(vu16 *)0x04000060 |= 0x4000;
        break;
    case 0:
        *(vu16 *)0x04000060 &= ~0x4000;
        break;
    case 1:
        *(vu8 *)0x04000240 = 0x9b;
        *(vu16 *)0x04000060 |= 0x4000;
        break;
    case 4:
        *(vu8 *)0x04000242 = 0x9b;
        *(vu16 *)0x04000060 |= 0x4000;
        break;
    }
    func_02003690(gGXState[0]);
}
