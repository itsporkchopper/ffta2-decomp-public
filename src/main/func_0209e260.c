#include "types.h"
extern u32 func_02093bb8(void);
extern void func_02098dec(u32 a, u32 b);
s32 func_0209e260(u8 *self, u8 *p) {
    func_02098dec(func_02093bb8(), p[2]);
    return 0x10;
}
