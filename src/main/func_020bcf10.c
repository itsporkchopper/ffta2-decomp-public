#include "types.h"
typedef struct { u32 pad : 19; u32 f : 1; } W;
extern u8 *func_020bca7c(void);
extern W *func_020bce48(s32 i);
extern void func_02009594(void *, u32, u32);
void func_020bcf10(void) {
    s32 i;
    func_02009594(func_020bca7c() + 0x14d0, 0, 0x100);
    i = 0;
    goto cond;
body:
    func_020bce48(i)->f = 1;
    i++;
cond:
    if (i < 0x40) goto body;
}
