#pragma opt_common_subs off
#pragma opt_loop_invariants off
#include "types.h"

typedef struct { u8 b0; u8 pad; u16 h2; u32 w4; } T;

extern void NNS_SndArcGetCurrent(void);
extern T *NNS_SndArcGetPlayerInfo(u32 i);
extern void NNS_SndPlayerSetPlayableSeqCount(u32 i, u32 v);
extern void NNS_SndPlayerSetAllocatableChannel(u32 i, u32 v);
extern u32 NNS_SndPlayerCreateHeap(u32 i, u32 a, u32 b);


u32 NNS_SndArcPlayerSetup(u32 a)
{
    s32 i;
    T *p;
    s32 j;
    NNS_SndArcGetCurrent();
    for (i = 0; i < 0x20; i++) {
        p = NNS_SndArcGetPlayerInfo(i);
        if (p != 0) {
            NNS_SndPlayerSetPlayableSeqCount(i, p->b0);
            NNS_SndPlayerSetAllocatableChannel(i, p->h2);
            if (p->w4 != 0 && a != 0) {
                for (j = 0; j < p->b0; j++) {
                    if (NNS_SndPlayerCreateHeap(i, a, p->w4) == 0) {
                        return 0;
                    }
                }
            }
        }
    }
    return 1;
}
