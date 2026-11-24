#include "types.h"
extern void MI_CpuCopy8(void *dst, void *src, u32 n);
extern void func_0208610c(void *p);
void func_020a57e0(void *src, u8 **pp, s32 idx, s32 flag)
{
    u8 *base = *pp;
    s32 off = idx * 0x280 + 0x21;
    MI_CpuCopy8(base + off, src, 0x280);
    if (flag == 0) return;
    func_0208610c(*pp);
    *pp = 0;
}
