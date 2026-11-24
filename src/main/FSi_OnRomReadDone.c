#include "types.h"

extern s32 func_020106b0(u32);
extern void FS_NotifyArchiveAsyncEnd(u32, u32);

void FSi_OnRomReadDone(u32 archive)
{
    u32 result;
    if (func_020106b0(archive) != 0) {
        result = 5;
    } else {
        result = 0;
    }
    FS_NotifyArchiveAsyncEnd(archive, result);
}
