#include "types.h"

typedef struct { u32 n : 24; u32 fl : 8; } W;

extern W *NNS_SndArcGetWaveArcInfo(u32 a);
extern u32 NNS_SndArcGetFileAddress(u32 a);
extern u32 NnsSndArc_LoadWaveArchiveTable(u32 a, u32 b, u32 c);
extern u32 NnsSndArc_LoadWaveArchiveFile(u32 a, u32 b, u32 c);

u32 NNSi_SndArcLoadWaveArc(u32 a, u32 flags, u32 b, u32 c, u32 *out)
{
    W *w = NNS_SndArcGetWaveArcInfo(a);
    u32 r;
    if (w == 0) {
        return 5;
    }
    if (flags & 4) {
        if (w->fl & 1) {
            r = NnsSndArc_LoadWaveArchiveTable(w->n, b, c);
        } else {
            r = NnsSndArc_LoadWaveArchiveFile(w->n, b, c);
        }
        if (r == 0) {
            return 9;
        }
    } else {
        r = NNS_SndArcGetFileAddress(w->n);
    }
    if (out != 0) {
        *out = r;
    }
    return 0;
}
