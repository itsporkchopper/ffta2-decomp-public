#include "types.h"
extern void func_02090780(u32 a);
extern u32 *Map_GetSavedAnimationStateByIndex(u32 a);
s32 func_0209dd5c(u8 *self, u8 *p) {
    u32 *w;
    func_02090780(p[2]);
    w = Map_GetSavedAnimationStateByIndex(p[2]);
    *w = (*w & ~0x30000) | 0x100000;
    return 0x10;
}
