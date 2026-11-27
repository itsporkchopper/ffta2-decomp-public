#include "types.h"
extern u8 gMapBackgroundPathFmt[];
extern void OS_SPrintf(void *, void *, u32);
extern void Map_QueueAllocatedFileRead(void *);
void Map_QueueBackgroundReadByName(u32 a)
{
    u8 buf[0x40];
    OS_SPrintf(buf, gMapBackgroundPathFmt, a);
    Map_QueueAllocatedFileRead(buf);
}
