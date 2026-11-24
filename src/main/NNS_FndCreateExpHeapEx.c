#include "types.h"

extern void *ExpHeap_Init(void *start, u32 end, u16 group);

void *NNS_FndCreateExpHeapEx(u32 startAddress, u32 sizeBytes, u16 options)
{
    u32 endAddress = (sizeBytes + startAddress) & ~3;

    startAddress = (startAddress + 3) & ~3;
    if (startAddress > endAddress || endAddress - startAddress < 0x4c) {
        return 0;
    }
    return ExpHeap_Init((void *)startAddress, endAddress, options);
}
