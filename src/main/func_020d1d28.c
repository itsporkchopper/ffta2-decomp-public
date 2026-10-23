#include "types.h"
extern void func_020d1c98(u32, u32, u32, u32);
extern void func_0205e9c0(u32, u32);
extern void func_0205eaec(u32, u32, u32);
void func_020d1d28(u32 a, u8 *b, u32 c, u32 d)
{
    func_020d1c98(a, c, d, b[0x21b]);
    func_0205e9c0(c, (u16)*(u32 *)(b + 0x200));
    func_0205eaec(c, *(u32 *)(b + 0x208), *(u32 *)(b + 0x20c));
}
