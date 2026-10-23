#include "types.h"
extern void func_020bcf58(void);
extern void func_020bd028(void);
extern void func_020990e4(u32 a, u32 b);
s32 func_0209dc54(u8 *self, u8 *p) {
    if (p[2] == 0xff) {
        func_020bcf58();
        *(void **)(self + 0x1c) = (void *)func_020bd028;
        return 0x15;
    }
    func_020990e4(p[2], p[3] != 0);
    return 0x10;
}
