#include "types.h"
extern u16 gGXState;
extern void func_02003690(u32);
u32 resetBankForX_(u16 *p) {
    u16 v = *p;
    *p = 0;
    gGXState |= v;
    func_02003690(v);
    return v;
}
