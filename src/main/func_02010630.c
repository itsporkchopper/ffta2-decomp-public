#include "types.h"
extern void PXI_Init(void);
extern void PXI_SetFifoRecvCallback(u32, void *);
extern void func_0201065c(void);
extern struct { u32 f0; u32 f4; } data_02121380;
void func_02010630(void) {
    PXI_Init();
    PXI_SetFifoRecvCallback(0xe, (void *)func_0201065c);
    data_02121380.f4 = 0;
}
