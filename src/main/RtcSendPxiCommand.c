#include "types.h"
extern s32 PXI_SendWordByFifo(u32, u32, u32);
BOOL RtcSendPxiCommand(u32 a) {
    return PXI_SendWordByFifo(5, (a << 8) & 0x7f00, 0) >= 0;
}
