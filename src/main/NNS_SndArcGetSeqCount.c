#include "types.h"
typedef struct H { u8 pad[0x8c]; u8 *f8c; } H;
extern H *gNnsCurrentSoundArchive;
u32 NNS_SndArcGetSeqCount(void)
{
    u8 *b = gNnsCurrentSoundArchive->f8c;
    u32 o = *(u32 *)(b + 8);
    u32 *t = (u32 *)(o == 0 ? 0 : b + o);
    if (t == 0) return 0;
    return *t;
}
