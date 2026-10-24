#include "types.h"
extern void func_02009594(void *, u32, u32);
extern void func_020845e8(u8, u8 *, u32, u8 *);
extern void func_02085c0c(u8 *dst, u8 *src, s32 a, s32 b, u8 w, u8 h, u32 pal);
void func_020846c8(u32 a, u8 *dst, u8 *tab, u32 pal)
{
    u8 buf[0x40];
    if (tab == 0) {
        func_02009594(dst, 0, 0x80);
        return;
    }
    func_020845e8((u32)(u8)a, buf, 0x40, tab);
    func_02085c0c(dst, buf, 0, 2, 0x10, 0x10, pal);
}
