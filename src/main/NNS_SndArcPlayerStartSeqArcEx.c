#include "types.h"

typedef struct { u8 pad0[4]; u16 h4; u8 pad6[2]; u8 b8; u8 b9; } T;

extern u32 *NNS_SndArcGetSeqArcInfo(u32 e);
extern u32 NNS_SndArcGetFileAddress(u32 a);
extern T *NNSi_SndSeqArcGetSeqInfo(u32 a, u32 b);
extern u32 NnsSndArc_StartArchiveSequence(u32 a, s32 b, s32 c, s32 d, T *e, u32 f, u32 g, u32 h);

u32 NNS_SndArcPlayerStartSeqArcEx(u32 a, s32 b, s32 c, s32 d, u32 e, u32 f)
{
    u32 *p = NNS_SndArcGetSeqArcInfo(e);
    u32 r;
    T *t;
    if (p == 0) {
        return 0;
    }
    r = NNS_SndArcGetFileAddress(*p);
    if (r == 0) {
        return 0;
    }
    t = NNSi_SndSeqArcGetSeqInfo(r, f);
    if (t == 0) {
        return 0;
    }
    if (d < 0) {
        d = t->b8;
    }
    if (c < 0) {
        c = t->h4;
    }
    if (b < 0) {
        b = t->b9;
    }
    return NnsSndArc_StartArchiveSequence(a, b, c, d, t, r, e, f);
}
