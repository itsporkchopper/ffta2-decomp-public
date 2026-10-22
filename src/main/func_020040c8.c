#include "types.h"
extern u16 data_0211e8e4;
extern void func_02003690(u32);
void func_020040c8(u32 m) {
    data_0211e8e4 |= m;
    func_02003690(m);
}
