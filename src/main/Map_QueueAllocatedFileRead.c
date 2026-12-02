#include "types.h"
extern u8 *gMapControl;
extern s32 Map_IsInitialized(void);
extern s32 FileEntry_QueueAllocatedRead(void *, s32, s32, s32);
s32 Map_QueueAllocatedFileRead(s32 pathAddress)
{
    if (Map_IsInitialized() == 0) return 0;
    return FileEntry_QueueAllocatedRead(gMapControl + 0x1c8, 6, pathAddress, 0);
}
