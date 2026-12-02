#include "types.h"
extern void MIi_CheckDma0SourceAddress(u32, u32, u32, u32);
extern void MIi_DmaSetParams_wait(u32, u32, u32, u32);
void MI_DmaCopy32(u32 ch, u32 source, u32 destination, u32 size) {
    vu32 *controlRegister;
    MIi_CheckDma0SourceAddress(ch, source, size, 0);
    if (size == 0) {
        return;
    }
    controlRegister = (vu32 *)(0x40000b0 + (ch * 3 + 2) * 4);
    while (*controlRegister & 0x80000000) {}
    MIi_DmaSetParams_wait(ch, source, destination, (size >> 2) | 0x84000000);
    while (*controlRegister & 0x80000000) {}
}
