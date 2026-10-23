#include "types.h"
extern s32 func_02091608(void);
extern void func_020262f8(u32 a, u32 b);
s32 func_0209ebd8(void *s, u8 *a) {
    if (func_02091608() == 0) return 0x10;
    func_020262f8(a[2], a[3]);
    return 0x10;
}
