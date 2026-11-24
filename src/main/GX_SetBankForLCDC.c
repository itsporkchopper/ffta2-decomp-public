#include "types.h"
extern u16 gGXState;
extern void func_02003690(u32);
void GX_SetBankForLCDC(u32 m) {
    gGXState |= m;
    func_02003690(m);
}
