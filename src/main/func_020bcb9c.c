#include "types.h"
extern u8 *func_020bca7c(void);
extern void func_02009594(void *, u32, u32);
void func_020bcb9c(s32 a) {
    u8 *p = func_020bca7c();
    if (a != 0) return;
    func_02009594(p + 0x13c4, 0, 0x108);
}
