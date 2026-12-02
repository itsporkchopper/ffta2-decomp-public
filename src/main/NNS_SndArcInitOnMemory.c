#include "types.h"
typedef struct SoundArchiveFileEntry { u32 fileOffset; u32 f4; u32 fileAddress; u32 fc; } SoundArchiveFileEntry;
typedef struct SoundArchiveFileTable { u8 pad[8]; u32 entryCount; SoundArchiveFileEntry entries[1]; } SoundArchiveFileTable;
typedef struct SoundArchiveView {
    u8 p0[0x10]; u32 f10; u8 p14[4]; u32 infoBlockOffset; u8 p1c[4]; u32 fileTableOffset;
    u8 p24[0x0c]; u32 f30; u8 file[0x50]; SoundArchiveFileTable *fileTable; u32 f88; u32 infoBlock; u32 readChunkLimit;
} SoundArchiveView;
extern SoundArchiveView *gNnsCurrentSoundArchive;
extern void MIi_CpuCopy32(u32 a, void *b, u32 c);
#pragma opt_strength_reduction off
void NNS_SndArcInitOnMemory(SoundArchiveView *archive, u32 baseAddress)
{
    u32 i, entryByteOffset;
    MIi_CpuCopy32(baseAddress, archive, 0x30);
    archive->infoBlock = archive->infoBlockOffset == 0 ? 0 : baseAddress + archive->infoBlockOffset;
    archive->fileTable = (SoundArchiveFileTable *)(archive->fileTableOffset == 0 ? 0 : baseAddress + archive->fileTableOffset);
    archive->f88 = archive->f10 == 0 ? 0 : baseAddress + archive->f10;
    archive->readChunkLimit = 0;
    i = 0;
    if (i < archive->fileTable->entryCount) {
        entryByteOffset = i;
        do {
            SoundArchiveFileEntry *entry = (SoundArchiveFileEntry *)((u8 *)archive->fileTable + 0xc + entryByteOffset);
            entry->fileAddress = entry->fileOffset == 0 ? 0 : baseAddress + entry->fileOffset;
            entryByteOffset += 0x10;
            i++;
        } while (i < archive->fileTable->entryCount);
    }
    archive->f30 = 0;
    gNnsCurrentSoundArchive = archive;
}
