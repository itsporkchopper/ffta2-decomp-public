#include "types.h"

typedef struct {
    u8 pad0[8];
    void *heap;
    void *fc;
} N;

typedef struct {
    u8 pad0[0xc];
    u8 list[0x18];
} E;

extern E gNnsPlayers[];
extern N *NNS_FndGetNextListObject(void *list, void *prev);
extern void NNS_FndRemoveListObject(void *list, void *n);
extern void NNS_SndHeapClear(void *heap);

void *NNSi_SndPlayerAllocHeap(u32 playerIndex, N *handle)
{
    E *player = &gNnsPlayers[playerIndex];
    N *heapNode = NNS_FndGetNextListObject(player->list, 0);
    if (heapNode == 0) {
        return 0;
    }
    NNS_FndRemoveListObject(player->list, heapNode);
    heapNode->fc = handle;
    *(N **)((u8 *)handle + 8) = heapNode;
    NNS_SndHeapClear(heapNode->heap);
    return heapNode->heap;
}
