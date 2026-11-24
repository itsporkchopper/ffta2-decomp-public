#include "types.h"
extern void func_020092e0(u32, s32);
extern void MIi_CheckDma0SourceAddress(u32, u32, u32, u32);
extern void MIi_DmaSetParams(u32, u32, u32, u32);
void func_020099d8(u32 ch, u32 a, u32 b, u32 size) {
    vu32 *ctl;
    func_020092e0(ch, -1);
    MIi_CheckDma0SourceAddress(ch, a, size, 0x1000000);
    if (size == 0) {
        return;
    }
    ctl = (vu32 *)(0x40000b0 + (ch * 3 + 2) * 4);
    while (*ctl & 0x80000000) {}
    MIi_DmaSetParams(ch, a, b, 0xaf000001);
}
