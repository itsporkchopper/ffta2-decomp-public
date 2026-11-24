#include "types.h"

typedef struct {
    u16 f0;
    u16 pad2;
    void (*cb)(u32, u32, u32);
    u8 pad8[8];
    u16 f10;
    u16 pad12;
    u32 f14;
    u8 pad18[0x1c];
    u16 f34;
    u16 f36;
    u16 f38;
    u16 f3a;
} T;

extern T data_021209d0;
extern void func_0200ab20(void);
extern s32 PXI_IsCallbackReady(u32, u32);
extern void PXI_SetFifoRecvCallback(u32, void *);
extern void func_0200d748(void);

void func_0200d9c8(void)
{
    if (data_021209d0.f0 != 0) {
        return;
    }
    data_021209d0.f0 = 1;
    func_0200ab20();
    data_021209d0.f10 = 0;
    data_021209d0.cb = 0;
    data_021209d0.f14 = 0;
    data_021209d0.f36 = 0;
    data_021209d0.f34 = 0;
    data_021209d0.f3a = 0;
    data_021209d0.f38 = 0;
    while (PXI_IsCallbackReady(6, 1) == 0) {
    }
    PXI_SetFifoRecvCallback(6, func_0200d748);
}
