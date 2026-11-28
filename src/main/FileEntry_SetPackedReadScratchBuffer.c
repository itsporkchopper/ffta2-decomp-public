#include "types.h"

typedef struct {
    u32 pad[7];
    u32 f1c;
} S;

void FileEntry_SetPackedReadScratchBuffer(S *s, u32 packedReadScratchBuffer)
{
    s->f1c = packedReadScratchBuffer;
}
