#include "types.h"
typedef struct SoundArchiveFileEntry { u32 a[4]; } SoundArchiveFileEntry;
typedef struct SoundArchiveFileTable { u8 pad[8]; u32 entryCount; SoundArchiveFileEntry entries[1]; } SoundArchiveFileTable;
typedef struct SoundArchiveView { u8 pad[0x34]; u8 file[0x50]; SoundArchiveFileTable *fileTable; u32 f88; u32 infoBlock; u32 readChunkLimit; } SoundArchiveView;
extern SoundArchiveView *gNnsCurrentSoundArchive;
extern s32 FS_SeekFile(void *file, u32 position, u32 mode);
extern s32 FS_ReadFile(void *file, u8 *buf, s32 n);
#pragma opt_lifetimes off
s32 NNS_SndArcReadFile(u32 fileIndex, u8 *buf, s32 count, u32 startOffset)
{
    s32 totalRead;
    s32 chunkLimit;
    SoundArchiveView *archive;
    SoundArchiveFileEntry *entry;
    s32 chunk;
    SoundArchiveFileTable *fileTable;
    s32 bytesRead;
    archive = gNnsCurrentSoundArchive;
    fileTable = archive->fileTable;
    if (fileIndex >= fileTable->entryCount) return -1;
    entry = &fileTable->entries[fileIndex];
    chunkLimit = archive->readChunkLimit;
    if (chunkLimit == 0) chunkLimit = count;
    totalRead = 0;
    if (count > 0) {
        do {
            chunk = count - totalRead;
            if (chunk > chunkLimit) chunk = chunkLimit;
            if ((u32)chunk > entry->a[1] - startOffset) chunk = entry->a[1] - startOffset;
            if (chunk == 0) break;
            if (FS_SeekFile(archive->file, entry->a[0] + startOffset, 0) == 0) return -1;
            bytesRead = FS_ReadFile(archive->file, buf, chunk);
            if (bytesRead < 0) return bytesRead;
            totalRead += bytesRead;
            startOffset += bytesRead;
            buf += bytesRead;
        } while (totalRead < count);
    }
    return totalRead;
}
