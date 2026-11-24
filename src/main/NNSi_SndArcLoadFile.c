#include "types.h"

extern u32 NNS_SndArcGetFileSize(u32 a);
extern u32 NNS_SndHeapAlloc(u32 a, u32 b, u32 c, u32 d, u32 e);
extern u32 NNS_SndArcReadFile(u32 a, u32 b, u32 c, u32 d);
extern void DC_StoreRange(u32 a, u32 b);

u32 NNSi_SndArcLoadFile(u32 a, u32 b, u32 c, u32 d, u32 e)
{
    u32 r5 = NNS_SndArcGetFileSize(a);
    u32 r4;
    if (r5 == 0) {
        return 0;
    }
    if (e == 0) {
        return 0;
    }
    r4 = NNS_SndHeapAlloc(e, r5 + 0x20, b, c, d);
    if (r4 == 0) {
        return 0;
    }
    if (r5 != NNS_SndArcReadFile(a, r4, r5, 0)) {
        return 0;
    }
    DC_StoreRange(r4, r5);
    return r4;
}
