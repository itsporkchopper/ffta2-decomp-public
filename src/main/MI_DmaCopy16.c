#include "types.h"
extern void MIi_CheckDma0SourceAddress(u32, u32, u32, u32);
extern void func_01ff84c0(u32, u32, u32, u32);
void MI_DmaCopy16(u32 ch, u32 a, u32 b, u32 size) {
    vu32 *ctl;
    if (size == 0) {
        return;
    }
    MIi_CheckDma0SourceAddress(ch, a, size, 0);
    ctl = (vu32 *)(0x40000b0 + (ch * 3 + 2) * 4);
    while (*ctl & 0x80000000) {}
    func_01ff84c0(ch, a, b, (size >> 1) | 0x80000000);
    while (*ctl & 0x80000000) {}
}
