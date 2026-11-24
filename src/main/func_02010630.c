#include "types.h"
extern void func_0200ab20(void);
extern void PXI_SetFifoRecvCallback(u32, void *);
extern void func_0201065c(void);
extern struct { u32 f0; u32 f4; } data_02121380;
void func_02010630(void) {
    func_0200ab20();
    PXI_SetFifoRecvCallback(0xe, (void *)func_0201065c);
    data_02121380.f4 = 0;
}
