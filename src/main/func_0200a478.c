#include "types.h"
extern s32 PXI_SendWordByFifo(u32, u32, u32);
void func_0200a478(void) {
    while (PXI_SendWordByFifo(7, 0, 0) < 0) {}
}
