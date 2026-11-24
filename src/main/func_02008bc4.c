#include "types.h"
extern u16 OSi_IsResetOccurred[];
extern void func_0200ab20(void);
extern s32 PXI_IsCallbackReady(u32, u32);
extern void PXI_SetFifoRecvCallback(u32, void *);
extern void func_02008c18(void);
void func_02008bc4(void) {
    if (OSi_IsResetOccurred[1] != 0) return;
    OSi_IsResetOccurred[1] = 1;
    func_0200ab20();
    while (PXI_IsCallbackReady(0xc, 1) == 0) {}
    PXI_SetFifoRecvCallback(0xc, func_02008c18);
}
