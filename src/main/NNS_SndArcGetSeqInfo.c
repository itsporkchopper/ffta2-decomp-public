#include "types.h"
typedef struct OffsetTable { u32 count; u32 offsets[1]; } OffsetTable;
typedef struct SoundArchiveView { u8 pad[0x8c]; u8 *infoBlock; } SoundArchiveView;
extern SoundArchiveView *gNnsCurrentSoundArchive;
u8 *NNS_SndArcGetSeqInfo(s32 seqIndex)
{
    SoundArchiveView *archive = gNnsCurrentSoundArchive;
    u8 *infoBlock = archive->infoBlock;
    u32 tableOffset = *(u32 *)(infoBlock + 0x8);
    OffsetTable *table = (OffsetTable *)(tableOffset == 0 ? 0 : infoBlock + tableOffset);
    u32 itemOffset;
    u8 *reloadedInfoBlock;
    if (table == 0) return 0;
    if (seqIndex < 0) return 0;
    if (seqIndex >= table->count) return 0;
    itemOffset = table->offsets[seqIndex];
    reloadedInfoBlock = archive->infoBlock;
    return itemOffset == 0 ? 0 : reloadedInfoBlock + itemOffset;
}
