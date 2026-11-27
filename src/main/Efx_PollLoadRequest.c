#include "types.h"
typedef struct { u32 fileEntry, b, c, d; } E;
extern E gEfxFirstLoadRequestFileEntry[];
extern s32 FileEntry_IsDone(u32 a);
extern void FileEntry_Close(u32 a);
s32 Efx_PollLoadRequest(u32 requestIndex)
{
    s32 status = FileEntry_IsDone(gEfxFirstLoadRequestFileEntry[requestIndex].fileEntry);
    if (status != 0) {
        FileEntry_Close(gEfxFirstLoadRequestFileEntry[requestIndex].fileEntry);
        gEfxFirstLoadRequestFileEntry[requestIndex].fileEntry = 0;
    }
    return status;
}
