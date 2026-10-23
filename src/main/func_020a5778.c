#include "types.h"
extern s32 func_02020000(void *p);
extern void func_0201ffe8(void *p);
extern void func_02009650(void *dst, void *src, u32 n);
s32 func_020a5778(void **hp, void *src, u8 *outb, u8 *buf)
{
    if (func_02020000(*hp) != 0) {
        func_0201ffe8(*hp);
        *hp = 0;
        if (src != 0) func_02009650(buf, src, 0x20);
        if (outb != 0) *outb = buf[0x20];
        return 1;
    }
    return 0;
}
