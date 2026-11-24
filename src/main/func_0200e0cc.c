#include "types.h"

typedef struct {
    u16 f0;
    u8 pad2[0xe];
    u32 f10;
    u8 pad14[4];
    u32 f18;
    u32 f1c;
} T;

typedef struct {
    u16 a;
    u8 pad[6];
} E;

extern T data_02120a0c;
extern E data_02120a4c[];
extern u32 data_02120a34;
extern void func_0200ab20(void);
extern s32 PXI_IsCallbackReady(u32, u32);
extern void PXI_SetFifoRecvCallback(u32, void *);
extern void func_0200795c(void *);
extern void func_0200e170(void);

void func_0200e0cc(void)
{
    s32 i;
    if (data_02120a0c.f0 != 0) {
        return;
    }
    data_02120a0c.f0 = 1;
    data_02120a0c.f18 = 0;
    data_02120a0c.f1c = 0;
    func_0200ab20();
    while (PXI_IsCallbackReady(8, 1) == 0) {
    }
    PXI_SetFifoRecvCallback(8, func_0200e170);
    for (i = 0; i < 5; i++) {
        data_02120a4c[i].a = 0;
    }
    func_0200795c(&data_02120a34);
    data_02120a0c.f10 = *(u32 *)0x27ffc3c;
}
