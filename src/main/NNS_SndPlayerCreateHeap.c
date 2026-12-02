#include "types.h"

typedef struct {
    u8 pad0[8];
    u32 heap;
    u32 fc;
    u32 playerIndex;
} PlayerHeapBlock;

typedef struct {
    u8 pad[0xc];
    u8 heapList[0x18];
} PlayerEntry;

extern PlayerEntry gNnsPlayers[];
extern PlayerHeapBlock *NNS_SndHeapAlloc(u32 heap, u32 size, void *callback, u32 z, u32 y);
extern u32 NNS_SndHeapCreate(void *startAddress, u32 size);
extern void NNS_FndAppendListObject(void *list, void *node);
extern void NnsSeqPlayer_DisposeHeap(void);

u32 NNS_SndPlayerCreateHeap(u32 playerIndex, u32 heap, u32 size)
{
    PlayerHeapBlock *block;
    u32 createdHeap;
    block = NNS_SndHeapAlloc(heap, size + 0x14, (void *)NnsSeqPlayer_DisposeHeap, 0, 0);
    if (block == 0) {
        return 0;
    }
    block->fc = 0;
    block->playerIndex = playerIndex;
    block->heap = 0;
    createdHeap = NNS_SndHeapCreate((u8 *)block + 0x14, size);
    if (createdHeap == 0) {
        return 0;
    }
    block->heap = createdHeap;
    NNS_FndAppendListObject(gNnsPlayers[playerIndex].heapList, block);
    return 1;
}
