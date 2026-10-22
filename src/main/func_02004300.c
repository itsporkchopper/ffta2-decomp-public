#include "types.h"
extern u16 data_0211e8e4;
extern void func_02003690(u32);
u32 func_02004300(u16 *p) {
    u16 v = *p;
    *p = 0;
    data_0211e8e4 |= v;
    func_02003690(v);
    return v;
}
