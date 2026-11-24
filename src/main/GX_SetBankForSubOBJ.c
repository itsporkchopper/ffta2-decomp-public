#include "types.h"
extern u16 gGXState[];
extern void func_02003690(u32);
void GX_SetBankForSubOBJ(s32 m) {
    gGXState[0] = ~m & (gGXState[0] | gGXState[10]);
    gGXState[10] = m;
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
    func_02003690(gGXState[0]);
}
