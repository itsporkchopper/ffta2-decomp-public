#include "types.h"
typedef struct SoundArchiveFileEntry { u32 a[4]; } SoundArchiveFileEntry;
typedef struct SoundArchiveFileTable { u8 pad[0xc]; SoundArchiveFileEntry entries[1]; } SoundArchiveFileTable;
typedef struct SoundArchiveView { u8 pad[0x84]; SoundArchiveFileTable *fileTable; } SoundArchiveView;
extern SoundArchiveView *gNnsCurrentSoundArchive;
void NNS_SndArcSetFileAddress(u32 fileIndex, u32 fileAddress)
{
    gNnsCurrentSoundArchive->fileTable->entries[fileIndex].a[2] = fileAddress;
}
