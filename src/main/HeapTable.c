#include "types.h"

typedef struct {
    u32 baseAddress;
    u32 heapHandle;
} MemHeapTableEntry;

MemHeapTableEntry gHeapTable[17];
extern s32 gArenaBackingHeapIds[9];

MemHeapTableEntry *Mem_GetHeapEntry(u32 heapId)
{
    if (heapId > 0x10) {
        heapId = 0x10;
    }
    return &gHeapTable[heapId];
}

extern u32 Mem_GetMainHeapBase(void);
extern u32 OS_GetArenaLo(u32 n);
extern u32 OS_GetArenaHi(u32 n);
extern u32 OS_InitAlloc(u32 idx, u32 b, u32 c, u32 count);
extern void OS_SetArenaLo(u32 n, u32 b);
extern u32 OS_CreateHeap(u32 idx, u32 b, u32 c);
extern void OS_SetCurrentHeap(u32 idx, u32 b);
extern s32 OS_GetTotalFreeSize(u32 idx, u32 b);
extern u32 OS_AllocFromHeap(u32 a, u32 b, u32 c);
extern u32 NNS_FndCreateExpHeapEx(u32 startAddress, u32 sizeBytes, u32 options);
extern void NNS_FndSetAllocModeForExpHeap(u32 a, u32 b);

void Mem_InitializeArenaHeap(u32 arenaId, u32 heapId, s32 heapByteCount, u32 baseOffsetOrHeapCount)
{
    s32 *arenaBackingHeapIds = gArenaBackingHeapIds;
    MemHeapTableEntry *heapEntry = Mem_GetHeapEntry(heapId);
    if (heapEntry == 0) {
        return;
    }
    heapEntry->heapHandle = 0;
    if (arenaId == 0) {
        u32 mainHeapBase = Mem_GetMainHeapBase();
        arenaBackingHeapIds[arenaId] = 0;
        heapEntry->baseAddress = mainHeapBase + baseOffsetOrHeapCount;
    } else {
        if (arenaBackingHeapIds[arenaId] < 0) {
            u32 arenaLowAddress = OS_GetArenaLo(arenaId);
            u32 arenaHighAddress = OS_GetArenaHi(arenaId);
            u32 arenaLowAfterDescriptors = OS_InitAlloc(arenaId, arenaLowAddress, arenaHighAddress, baseOffsetOrHeapCount);
            OS_SetArenaLo(arenaId, arenaLowAfterDescriptors);
            if (arenaId == 3) {
                return;
            }
            arenaLowAddress = OS_GetArenaLo(arenaId);
            arenaHighAddress = OS_GetArenaHi(arenaId);
            arenaBackingHeapIds[arenaId] = OS_CreateHeap(arenaId, arenaLowAddress, arenaHighAddress);
            OS_SetCurrentHeap(arenaId, arenaBackingHeapIds[arenaId]);
        }
        if (heapByteCount < 0) {
            heapByteCount = OS_GetTotalFreeSize(arenaId, arenaBackingHeapIds[arenaId]);
        }
        heapEntry->baseAddress = OS_AllocFromHeap(arenaId, arenaBackingHeapIds[arenaId], heapByteCount);
    }
    heapEntry->heapHandle = NNS_FndCreateExpHeapEx(heapEntry->baseAddress, heapByteCount, 2);
    NNS_FndSetAllocModeForExpHeap(heapEntry->heapHandle, 1);
}

extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void Mem_InitializeArenaHeap(u32 arenaId, u32 b, s32 heapByteCount, u32 baseOffsetOrHeapCount);

void Mem_InitializeDefaultArenaLayout(void)
{
    MI_CpuFill8(gHeapTable, 0, sizeof(gHeapTable));
    MI_CpuFill8(gArenaBackingHeapIds, 0xff, sizeof(gArenaBackingHeapIds));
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
