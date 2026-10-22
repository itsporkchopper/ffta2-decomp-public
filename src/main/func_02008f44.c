#include "types.h"
extern void func_02009364(u32, u32, u32, u32);
extern void func_01ff84c0(u32, u32, u32, u32);
void func_02008f44(u32 ch, u32 a, u32 b, u32 size) {
    vu32 *ctl;
    func_02009364(ch, a, size, 0);
    if (size == 0) {
        return;
    }
    ctl = (vu32 *)(0x40000b0 + (ch * 3 + 2) * 4);
    while (*ctl & 0x80000000) {}
    func_01ff84c0(ch, a, b, (size >> 2) | 0x84000000);
    while (*ctl & 0x80000000) {}
}
