#include "types.h"

extern const u16 data_0211b0d0[];
extern s32 UiElement_FindById(void *p, s32 n);
extern s32 func_ov000_01ffcf68(void);
extern void func_020e6550(s32 a, s32 b, s32 c);

void func_020df524(u8 *self)
{
    u32 i = 0;
    s32 h;

    goto cond;
body:
    h = UiElement_FindById(self + 0x24, data_0211b0d0[i]);
    func_020e6550(h, 2, func_ov000_01ffcf68());
    i++;
cond:
    if (i < 5) goto body;
}
