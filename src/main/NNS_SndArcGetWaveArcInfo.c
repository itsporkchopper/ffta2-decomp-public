#include "types.h"
typedef struct OffsetTable { u32 count; u32 offsets[1]; } OffsetTable;
typedef struct SoundArchiveView { u8 pad[0x8c]; u8 *infoBlock; } SoundArchiveView;
extern SoundArchiveView *gNnsCurrentSoundArchive;
u8 *NNS_SndArcGetWaveArcInfo(s32 waveArcIndex)
{
    SoundArchiveView *archive = gNnsCurrentSoundArchive;
    u8 *infoBlock = archive->infoBlock;
    u32 tableOffset = *(u32 *)(infoBlock + 0x14);
    OffsetTable *table = (OffsetTable *)(tableOffset == 0 ? 0 : infoBlock + tableOffset);
    u32 itemOffset;
    u8 *reloadedInfoBlock;
    if (table == 0) return 0;
    if (waveArcIndex < 0) return 0;
    if (waveArcIndex >= table->count) return 0;
    itemOffset = table->offsets[waveArcIndex];
    reloadedInfoBlock = archive->infoBlock;
    return itemOffset == 0 ? 0 : reloadedInfoBlock + itemOffset;
}
