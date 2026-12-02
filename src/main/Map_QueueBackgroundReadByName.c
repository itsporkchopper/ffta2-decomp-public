#include "types.h"
extern u8 gMapBackgroundPathFmt[];
extern void OS_SPrintf(void *, void *, u32);
extern s32 Map_QueueAllocatedFileRead(void *);
s32 Map_QueueBackgroundReadByName(u32 fileName)
{
    u8 buf[0x40];
    OS_SPrintf(buf, gMapBackgroundPathFmt, fileName);
    return Map_QueueAllocatedFileRead(buf);
}
