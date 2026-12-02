#include "types.h"
typedef struct SoundArchiveFileEntry { u32 a[4]; } SoundArchiveFileEntry;
typedef struct SoundArchiveFileTable { u8 pad[8]; u32 entryCount; SoundArchiveFileEntry entries[1]; } SoundArchiveFileTable;
typedef struct SoundArchiveView { u8 pad[0x84]; SoundArchiveFileTable *fileTable; } SoundArchiveView;
extern SoundArchiveView *gNnsCurrentSoundArchive;
u32 NNS_SndArcGetFileAddress(u32 fileIndex)
{
    SoundArchiveFileTable *fileTable = gNnsCurrentSoundArchive->fileTable;
    if (fileIndex >= fileTable->entryCount) return 0;
    return fileTable->entries[fileIndex].a[2];
}
