#include "types.h"
extern void MIi_CheckAnotherAutoDMA(u32, s32);
extern void MIi_CheckDma0SourceAddress(u32, u32, u32, u32);
extern void MIi_DmaSetParams(u32, u32, u32, u32);
void MIi_CardDmaCopy32(u32 ch, u32 a, u32 b, u32 size) {
    vu32 *ctl;
    MIi_CheckAnotherAutoDMA(ch, -1);
    MIi_CheckDma0SourceAddress(ch, a, size, 0x1000000);
    if (size == 0) {
        return;
    }
    ctl = (vu32 *)(0x40000b0 + (ch * 3 + 2) * 4);
    while (*ctl & 0x80000000) {}
    MIi_DmaSetParams(ch, a, b, 0xaf000001);
}
