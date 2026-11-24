#include "types.h"
extern void MIi_CheckDma0SourceAddress(u32, u32, u32, u32);
extern void MI_WaitDma(u32);
extern void OSi_EnterDmaCallback(u32, void (*)(u32), u32);
extern void MIi_DmaSetParams(u32, u32, u32, u32);
void MI_DmaCopy32Async(u32 ch, u32 a, u32 b, u32 size, void (*cb)(u32), u32 arg) {
    MIi_CheckDma0SourceAddress(ch, a, size, 0);
    if (size == 0) {
        if (cb != 0) {
            cb(arg);
        }
        return;
    }
    MI_WaitDma(ch);
    if (cb != 0) {
        OSi_EnterDmaCallback(ch, cb, arg);
        MIi_DmaSetParams(ch, a, b, (size >> 2) | 0xc4000000);
    } else {
        MIi_DmaSetParams(ch, a, b, (size >> 2) | 0x84000000);
    }
}
