#include "types.h"

extern void func_020b38ec(u8 *o);
extern void func_020b37c4(u8 *o, s32 a, s32 b, s32 c);

void func_020b3990(u8 *o, u16 n)
{
    u32 p = *(u32 *)(o + 0x88);
    if (p == 0) {
        return;
    }
    p = *(u16 *)(p + 0xa);
    *(u16 *)(o + 0x22) = p * n;
    *(u16 *)(o + 0x92) = *(u16 *)(o + 0x22);
    *(u16 *)(o + 0x98) = n;
    func_020b38ec(o);
    func_020b37c4(o, *(s16 *)(o + 0x9e), n, 0);
}
