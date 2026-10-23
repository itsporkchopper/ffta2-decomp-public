#include "types.h"
extern s32 func_02094160(u32 a);
extern void func_0206e718(s32 o, u32 b);
s32 func_0209ed88(void *s, u8 *a) {
    u32 f = a[3] != 0;
    func_0206e718(func_02094160(a[2]), f);
    return 0x10;
}
