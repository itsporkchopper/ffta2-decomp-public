#include "types.h"

extern u32 FrmHeap_AllocateHead(u32 h, u32 size, s32 align);
extern u32 FrmHeap_AllocateTail(u32 h, u32 size, s32 align);

u32 NNS_FndAllocFromFrmHeapEx(u32 h, u32 size, s32 align)
{
    if (size == 0) {
        size = 1;
    }
    size = (size + 3) & ~3;
    if (align >= 0) {
        return FrmHeap_AllocateHead(h + 0x24, size, align);
    }
    return FrmHeap_AllocateTail(h + 0x24, size, -align);
}
