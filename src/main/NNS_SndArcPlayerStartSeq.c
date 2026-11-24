#include "types.h"

typedef struct { u8 pad0[4]; u16 h4; u8 pad6[2]; u8 b8; u8 b9; } T;

extern T *NNS_SndArcGetSeqInfo(u32 b);
extern u32 NnsSndArc_StartSequence(u32 a, u32 b, u32 c, u32 d, T *e, u32 f);

u32 NNS_SndArcPlayerStartSeq(u32 a, u32 b)
{
    T *p = NNS_SndArcGetSeqInfo(b);
    if (p == 0) {
        return 0;
    }
    return NnsSndArc_StartSequence(a, p->b9, p->h4, p->b8, p, b);
}
