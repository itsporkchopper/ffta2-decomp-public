#include "types.h"
extern void func_02009df0(void);
extern void func_02009e04(void);
extern void DC_StoreRange(void *, u32);
void func_0200aab0(u8 *o, u32 i, u32 v) {
    func_02009df0();
    ((u32 *)(o + 0x3c))[i] = v;
    DC_StoreRange(&((u32 *)(o + 0x3c))[i], 4);
    func_02009e04();
}
