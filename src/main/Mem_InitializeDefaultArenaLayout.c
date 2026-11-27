#include "types.h"

extern u8 gHeapTable[];
extern u8 gArenaBackingHeapIds[];
extern void MI_CpuFill8(u8 *p, u32 v, u32 n);
extern void Mem_InitializeArenaHeap(u32 a, u32 b, s32 c, u32 d);

void Mem_InitializeDefaultArenaLayout(void)
{
    MI_CpuFill8(gHeapTable, 0, 0x88);
    MI_CpuFill8(gArenaBackingHeapIds, 0xff, 0x24);
    Mem_InitializeArenaHeap(0, 0, 0xc800, 0);
    Mem_InitializeArenaHeap(0, 1, 0x5d000, 0xc800);
    Mem_InitializeArenaHeap(0, 2, 0xd000, 0x69800);
    Mem_InitializeArenaHeap(0, 3, 0x23800, 0x76800);
    Mem_InitializeArenaHeap(0, 4, 0x32800, 0x9a000);
    Mem_InitializeArenaHeap(0, 5, 0x69800, 0xcc800);
    Mem_InitializeArenaHeap(0, 6, 0x64000, 0x136000);
    Mem_InitializeArenaHeap(0, 7, 0x1d000, 0x19a000);
    Mem_InitializeArenaHeap(0, 8, 0x26800, 0x1b7000);
    Mem_InitializeArenaHeap(0, 9, 0x7800, 0x1dd800);
    Mem_InitializeArenaHeap(3, 0xb, -1, 1);
    Mem_InitializeArenaHeap(4, 0xc, -1, 1);
    Mem_InitializeArenaHeap(5, 0xd, -1, 1);
}
