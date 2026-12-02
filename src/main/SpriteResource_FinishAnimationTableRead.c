#include "types.h"
typedef struct { u32 fileHandle; void *buffer; } R;
typedef struct { u8 pad[0xc]; void (*yield)(s32); } S;
extern s32 FileEntry_IsDone(u32 entry);
extern void FileEntry_Close(u32 slot);
extern void SpriteResource_DecodeAnimationTable(void *cache, void *encodedTable);
extern void Mem_Free(void *ptr);
void SpriteResource_FinishAnimationTableRead(void *cache, R *readRequest, S *task)
{
w:  if (FileEntry_IsDone(readRequest->fileHandle) == 0) {
        task->yield(1);
        goto w;
    }
    FileEntry_Close(readRequest->fileHandle);
    SpriteResource_DecodeAnimationTable(cache, readRequest->buffer);
    Mem_Free(readRequest->buffer);
}
