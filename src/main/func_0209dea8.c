#include "types.h"
extern void func_02094b34(void);
extern u32 Unit_ResolveSelector(u32 a);
extern void func_02094ab8(u32 a);
s32 func_0209dea8(u8 *self, u8 *p) {
    if (p[2] == 0xff) {
        func_02094b34();
    } else {
        func_02094ab8(Unit_ResolveSelector(p[2]));
    }
    return 0x10;
}
