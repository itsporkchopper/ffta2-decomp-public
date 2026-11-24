#include "types.h"

extern void MIi_CheckDma0SourceAddress(s32, u32, u32, s32);
extern void MIi_DmaSetParams(s32, u32, u32, u32);

void MI_SendGXCommand(s32 n, u32 src, u32 size) {
    vu32 *ctrl;
    if (size == 0) {
        return;
    }
    MIi_CheckDma0SourceAddress(n, src, size, 0);
    ctrl = (vu32 *)(0x40000b0 + (n * 3 + 2) * 4);
    while (*ctrl & 0x80000000) {
    }
    while (size != 0) {
        u32 chunk = size > 0x1d8 ? 0x1d8 : size;
        MIi_DmaSetParams(n, src, 0x4000400, 0x84400000 | (chunk >> 2));
        size -= chunk;
        src += chunk;
    }
    while (*ctrl & 0x80000000) {
    }
}
