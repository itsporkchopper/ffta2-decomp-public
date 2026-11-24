#include "types.h"
extern u16 gGXState[];
extern void func_02003690(u32);
void func_02004200(s32 m) {
    gGXState[0] = ~m & (gGXState[0] | gGXState[11]);
    gGXState[11] = m;
    if (m != 0) {
        if (m == 0x80) {
            *(vu32 *)0x04001000 |= 0x40000000;
            *(vu8 *)0x04000248 = 0x82;
        }
    } else {
        *(vu32 *)0x04001000 &= ~0x40000000;
    }
    func_02003690(gGXState[0]);
}
