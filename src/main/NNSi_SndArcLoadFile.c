#include "types.h"

extern u32 NNS_SndArcGetFileSize(u32 idx);
extern u32 NNS_SndHeapAlloc(u32 heap, u32 sizeBytes, u32 callback, u32 data1, u32 data2);
extern u32 NNS_SndArcReadFile(u32 idx, u32 buf, u32 count, u32 off);
extern void DC_StoreRange(u32 a, u32 b);

u32 NNSi_SndArcLoadFile(u32 fileId, u32 callback, u32 data1, u32 data2, u32 heap)
{
    u32 fileSize = NNS_SndArcGetFileSize(fileId);
    u32 buffer;
    if (fileSize == 0) {
        return 0;
    }
    if (heap == 0) {
        return 0;
    }
    buffer = NNS_SndHeapAlloc(heap, fileSize + 0x20, callback, data1, data2);
    if (buffer == 0) {
        return 0;
    }
    if (fileSize != NNS_SndArcReadFile(fileId, buffer, fileSize, 0)) {
        return 0;
    }
    DC_StoreRange(buffer, fileSize);
    return buffer;
}
