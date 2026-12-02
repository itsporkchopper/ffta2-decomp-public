#include "fs_rom_archive.h"

extern void MI_CpuFill8(void *, u32, u32);
void FS_InitArchive(FsArchive *archive) {
    MI_CpuFill8(archive, 0, sizeof(*archive));
    archive->syncQueue.tail = 0;
    archive->syncQueue.head = 0;
    archive->statusQueue.tail = 0;
    archive->statusQueue.head = 0;
}
