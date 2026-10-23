#include "types.h"
extern u8 *func_020bca7c(void);
extern void func_02009594(void *, u32, u32);
void func_020bd174(void) {
    func_02009594(func_020bca7c() + 0x15d8, 0, 0x14);
}
