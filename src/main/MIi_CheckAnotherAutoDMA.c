#include "types.h"
extern void OS_Terminate(void);
void MIi_CheckAnotherAutoDMA(s32 dmaNo, u32 timingType) {
    s32 i;
    vu32 *controlReg = (vu32 *)0x40000b8;
    for (i = 0; i < 3; i++, controlReg += 3) {
        u32 dmaControl;
        if (i == dmaNo) {
            continue;
        }
        dmaControl = *controlReg;
        if (!(dmaControl & 0x80000000) || (dmaControl &= 0x38000000) == timingType) {
            continue;
        }
        if (dmaControl == 0x8000000 && timingType == 0x10000000) {
            continue;
        }
        if (dmaControl == 0x10000000 && timingType == 0x8000000) {
            continue;
        }
        if (dmaControl == 0x18000000 || dmaControl == 0x20000000 || dmaControl == 0x28000000 || dmaControl == 0x30000000 || dmaControl == 0x38000000 || dmaControl == 0x8000000 || dmaControl == 0x10000000) {
            OS_Terminate();
        }
    }
}
