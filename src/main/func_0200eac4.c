#include "types.h"
typedef struct { u16 inited; u16 pad; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; u32 f18; u32 f1c; u32 f20; u32 f24; } G0200;
extern G0200 data_02120a74;
extern void func_0200ab20(void);
extern s32 PXI_IsCallbackReady(u32, u32);
extern void PXI_SetFifoRecvCallback(u32, void *);
extern void func_0200ebdc(void);
void func_0200eac4(void) {
    
    if (data_02120a74.inited != 0) return;
    data_02120a74.inited = 1;
    data_02120a74.f4 = 0;
    data_02120a74.f8 = 0;
    data_02120a74.f20 = 0;
    data_02120a74.fc = 0;
    data_02120a74.f10 = 0;
    func_0200ab20();
    while (PXI_IsCallbackReady(5, 1) == 0) {}
    PXI_SetFifoRecvCallback(5, func_0200ebdc);
}
