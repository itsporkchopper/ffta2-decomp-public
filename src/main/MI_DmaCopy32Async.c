#include "types.h"
extern void MIi_CheckDma0SourceAddress(u32, u32, u32, u32);
extern void MI_WaitDma(u32);
extern void OSi_EnterDmaCallback(u32, void (*)(u32), u32);
extern void MIi_DmaSetParams(u32, u32, u32, u32);
void MI_DmaCopy32Async(u32 ch, u32 source, u32 destination, u32 size, void (*callback)(u32), u32 callbackArg) {
    MIi_CheckDma0SourceAddress(ch, source, size, 0);
    if (size == 0) {
        if (callback != 0) {
            callback(callbackArg);
        }
        return;
    }
    MI_WaitDma(ch);
    if (callback != 0) {
        OSi_EnterDmaCallback(ch, callback, callbackArg);
        MIi_DmaSetParams(ch, source, destination, (size >> 2) | 0xc4000000);
    } else {
        MIi_DmaSetParams(ch, source, destination, (size >> 2) | 0x84000000);
    }
}
