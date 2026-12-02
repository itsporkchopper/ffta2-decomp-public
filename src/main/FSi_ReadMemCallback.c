#include "types.h"
typedef struct { u8 pad[0x28]; u8 *base; } FsMemoryArchive;
extern void MI_CpuCopy8(void *, void *, u32);
u32 FSi_ReadMemCallback(FsMemoryArchive *archive, u32 destination, u32 position, u32 size) {
    MI_CpuCopy8(archive->base + position, (void *)destination, size);
    return 0;
}
