#include "types.h"

extern u32 FrmHeap_Init(u32 start, u32 end, u32 b);

u32 NNS_FndCreateFrmHeapEx(u32 startAddress, u32 sizeBytes, u32 options)
{
    u32 endAddress = (sizeBytes + startAddress) & ~3;
    startAddress = (startAddress + 3) & ~3;
    if (startAddress > endAddress || endAddress - startAddress < 0x30) {
        return 0;
    }
    return FrmHeap_Init(startAddress, endAddress, options);
}
