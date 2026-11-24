#include "types.h"
typedef struct X { u32 f0; u16 f4; } X;
extern X *NNS_SndArcGetSeqInfo(u32 a);
extern s32 NNSi_SndArcLoadBank(u32 a, u32 b, u32 c, u32 d, u32 e);
extern u32 NnsSndArc_LoadSequenceFile(u32 a, u32 b, u32 c);
extern u32 NNS_SndArcGetFileAddress(u32 a);
u32 NNSi_SndArcLoadSeq(u32 a, u32 b, u32 c, u32 d, u32 *out)
{
    X *x = NNS_SndArcGetSeqInfo(a);
    u32 r;
    if (x == 0) return 2;
    r = NNSi_SndArcLoadBank(x->f4, b, c, d, 0);
    if (r != 0) return r;
    if (b & 1) {
        r = NnsSndArc_LoadSequenceFile(x->f0, c, d);
        if (r == 0) return 6;
    } else {
        r = NNS_SndArcGetFileAddress(x->f0);
    }
    if (out != 0) *out = r;
    return 0;
}
