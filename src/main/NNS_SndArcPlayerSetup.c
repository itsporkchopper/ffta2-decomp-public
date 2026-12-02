#pragma opt_common_subs off
#pragma opt_loop_invariants off
#include "types.h"

typedef struct { u8 playableSeqCount; u8 pad; u16 allocatableChannels; u32 heapSize; } PlayerInfoRecord;

extern void NNS_SndArcGetCurrent(void);
extern PlayerInfoRecord *NNS_SndArcGetPlayerInfo(u32 i);
extern void NNS_SndPlayerSetPlayableSeqCount(u32 i, u32 playableSeqCount);
extern void NNS_SndPlayerSetAllocatableChannel(u32 i, u32 allocatableChannels);
extern u32 NNS_SndPlayerCreateHeap(u32 i, u32 heap, u32 size);


u32 NNS_SndArcPlayerSetup(u32 heap)
{
    s32 i;
    PlayerInfoRecord *playerInfo;
    s32 j;
    NNS_SndArcGetCurrent();
    for (i = 0; i < 0x20; i++) {
        playerInfo = NNS_SndArcGetPlayerInfo(i);
        if (playerInfo != 0) {
            NNS_SndPlayerSetPlayableSeqCount(i, playerInfo->playableSeqCount);
            NNS_SndPlayerSetAllocatableChannel(i, playerInfo->allocatableChannels);
            if (playerInfo->heapSize != 0 && heap != 0) {
                for (j = 0; j < playerInfo->playableSeqCount; j++) {
                    if (NNS_SndPlayerCreateHeap(i, heap, playerInfo->heapSize) == 0) {
                        return 0;
                    }
                }
            }
        }
    }
    return 1;
}
