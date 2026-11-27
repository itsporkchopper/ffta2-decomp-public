#include "types.h"
typedef struct { u32 fileHandle; u8 *readBuffer; u32 f8, fc, f10, characterByteCount; u32 characterData; s32 characterOffset; u32 a:1; u32 b:1; } O;
extern s32 FileEntry_IsDone(void);
extern void FileEntry_Close(u32 h);
extern void MI_CpuCopy8(void *src, void *dst, u32 n);
extern u32 Mem_AllocByCategory(u32 a, u32 b);
extern u32 MenuGraphics_AcquireCharacterStagingBuffer(u32 a);
extern u32 Mem_AllocSigned(u32 a, u32 n);
extern void Mem_FreeAny(void *p);
s32 MenuGraphics_FinishCharacterLoad(O *characters)
{
    if (characters->fileHandle == 0) {
        return 1;
    }
    if (FileEntry_IsDone() != 0) {
        FileEntry_Close(characters->fileHandle);
        characters->fileHandle = 0;
        MI_CpuCopy8(characters->readBuffer, &characters->f8, 4);
        MI_CpuCopy8(characters->readBuffer + 4, &characters->fc, 4);
        MI_CpuCopy8(characters->readBuffer + 8, &characters->f10, 4);
        MI_CpuCopy8(characters->readBuffer + 12, &characters->characterByteCount, 4);
        if (characters->a == 1) {
            characters->characterData = Mem_AllocByCategory(characters->characterByteCount, 0);
        } else if (characters->b == 1) {
            characters->characterData = MenuGraphics_AcquireCharacterStagingBuffer(characters->characterByteCount);
        } else {
            characters->characterData = Mem_AllocSigned(5, characters->characterByteCount);
        }
        MI_CpuCopy8(characters->readBuffer + 16, (void *)characters->characterData, characters->characterByteCount);
        characters->characterOffset = -1;
        Mem_FreeAny(characters->readBuffer);
        characters->readBuffer = 0;
        return 1;
    }
    return 0;
}
