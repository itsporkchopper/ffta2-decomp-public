#include "types.h"
typedef struct { u32 f0; u32 f4; u32 f8; u32 fc; u8 pad10[8]; u32 f18; } D;
extern D data_021213a0;
extern u8 data_02121480[];
extern void func_020107fc(void);
extern void func_0200ab20(void);
extern s32 PXI_IsCallbackReady(u32, u32);
extern void PXI_SetFifoRecvCallback(u32, void *);
extern void func_02010c58(void);
extern void func_02010e4c(void);
extern void func_02010e78(void);
extern void func_02010ee8(void);
extern void func_02010efc(void *);
extern void func_02010b5c(u32);
void func_02010ba4(void) {
    if (data_021213a0.f8 != 0) return;
    data_021213a0.f8 = 1;
    func_020107fc();
    data_021213a0.fc = 0;
    func_0200ab20();
    while (PXI_IsCallbackReady(0xd, 1) == 0) {
    }
    PXI_SetFifoRecvCallback(0xd, (void *)func_02010e4c);
    func_02010c58();
    PXI_SetFifoRecvCallback(0xd, 0);
    PXI_SetFifoRecvCallback(0xd, (void *)func_02010e78);
    data_021213a0.f18 = 0;
    func_02010efc(data_02121480);
    PXI_SetFifoRecvCallback(0x11, (void *)func_02010ee8);
    func_02010b5c(0);
}
