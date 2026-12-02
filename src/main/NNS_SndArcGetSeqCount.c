#include "types.h"
typedef struct SoundArchiveView { u8 pad[0x8c]; u8 *infoBlock; } SoundArchiveView;
extern SoundArchiveView *gNnsCurrentSoundArchive;
u32 NNS_SndArcGetSeqCount(void)
{
    u8 *infoBlock = gNnsCurrentSoundArchive->infoBlock;
    u32 tableOffset = *(u32 *)(infoBlock + 8);
    u32 *table = (u32 *)(tableOffset == 0 ? 0 : infoBlock + tableOffset);
    if (table == 0) return 0;
    return *table;
}
