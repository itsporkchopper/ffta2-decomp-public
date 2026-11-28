#include "types.h"

extern s32 gFileEntryReadChunkSize;

void FileEntry_SetReadChunkSize(s32 readChunkSize)
{
    gFileEntryReadChunkSize = readChunkSize;
}
