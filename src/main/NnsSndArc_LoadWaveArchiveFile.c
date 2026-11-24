#include "types.h"

extern u32 NNS_SndArcGetFileAddress(u32 a);
extern u32 NNS_SndArcGetCurrent(void);
extern u32 NNSi_SndArcLoadFile(u32 a, u32 b, u32 c, u32 d, u32 e);
extern void NNS_SndArcSetFileAddress(u32 a, u32 b);
extern void NnsSndArc_DisposeWaveArchiveFile(void);

u32 NnsSndArc_LoadWaveArchiveFile(u32 a, u32 b, u32 c)
{
    u32 r = NNS_SndArcGetFileAddress(a);
    if (r == 0) {
        u32 x;
        if (c == 0) {
            x = 0;
        } else {
            x = NNS_SndArcGetCurrent();
        }
        r = NNSi_SndArcLoadFile(a, (u32)NnsSndArc_DisposeWaveArchiveFile, x, a, b);
        if (c != 0 && r != 0) {
            NNS_SndArcSetFileAddress(a, r);
        }
    }
    return r;
}
