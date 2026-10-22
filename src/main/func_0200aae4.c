#include "types.h"
extern void func_02009df0(void);
extern void func_02009e04(void);
u8 *func_0200aae4(u8 *o, u32 i) {
    u32 v;
    func_02009df0();
    v = ((u32 *)(o + 0x3c))[i];
    if (v != 0) {
        if (v < 0x2000000) v = (u32)(o + v);
    } else {
        v = 0;
    }
    func_02009e04();
    return (u8 *)v;
}
