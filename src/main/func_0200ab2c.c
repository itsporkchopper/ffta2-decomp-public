#include "types.h"
extern u16 data_021208c4;
extern u32 FifoRecvCallbackTable[];
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void OS_ResetRequestIrqMask(u32);
extern void OS_SetIrqFunction(u32, void *);
extern void OS_EnableIrqMask(u32);
extern void func_0200ad24(void);
void func_0200ab2c(void) {
    u32 irq = OS_DisableInterrupts();
    if (data_021208c4 == 0) {
        u8 *b = (u8 *)0x27ffc00;
        vu16 *sync = (vu16 *)0x4000180;
        s32 i;
        s32 t;
        u32 v;
        s32 n;
        data_021208c4 = 1;
        *(u32 *)(b + 0x388) = 0;
        for (i = 0; i < 32; i++) FifoRecvCallbackTable[i] = 0;
        *(vu16 *)0x4000184 = 0xc408;
        OS_ResetRequestIrqMask(0x40000);
        OS_SetIrqFunction(0x40000, func_0200ad24);
        OS_EnableIrqMask(0x40000);
        n = 0;
        for (;;) {
            v = *sync & 0xf;
            *sync = v << 8;
            if (v == 0 && n > 4) break;
            t = 1000;
            while ((*sync & 0xf) == v) {
                if (t <= 0) {
                    n = 0;
                    break;
                }
                t--;
            }
            n++;
        }
    }
    OS_RestoreInterrupts(irq);
}
