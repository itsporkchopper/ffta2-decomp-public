#include "types.h"
typedef struct { u32 fileEntry, b, c, d; } E;
extern E data_021298e8[];
extern s32 FileEntry_IsDone(u32 a);
extern void FileEntry_Close(u32 a);
s32 Efx_PollLoadRequest(u32 requestIndex)
{
    s32 status = FileEntry_IsDone(data_021298e8[requestIndex].fileEntry);
    if (status != 0) {
        FileEntry_Close(data_021298e8[requestIndex].fileEntry);
        data_021298e8[requestIndex].fileEntry = 0;
    }
    return status;
}
