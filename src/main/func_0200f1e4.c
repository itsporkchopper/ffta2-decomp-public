#include "types.h"
extern s32 PXI_SendWordByFifo(u32, u32, u32);
BOOL func_0200f1e4(u32 a) {
    return PXI_SendWordByFifo(5, (a << 8) & 0x7f00, 0) >= 0;
}
