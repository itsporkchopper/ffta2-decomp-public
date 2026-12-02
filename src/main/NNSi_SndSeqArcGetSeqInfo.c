#include "types.h"

typedef struct { s32 w0; u32 w4; u32 w8; } E;

E *NNSi_SndSeqArcGetSeqInfo(u8 *seqArc, s32 seqNo)
{
    E *seqInfo;
    if (seqNo < 0) {
        return 0;
    }
    if ((u32)seqNo >= *(u32 *)(seqArc + 0x1c)) {
        return 0;
    }
    seqInfo = (E *)(seqArc + 0x20) + seqNo;
    if (seqInfo->w0 == -1) {
        return 0;
    }
    return seqInfo;
}
