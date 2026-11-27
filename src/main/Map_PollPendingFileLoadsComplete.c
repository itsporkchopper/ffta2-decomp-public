#include "types.h"
extern u8 *gMapControl;
extern s32 Map_IsInitialized(void);
extern s32 FileEntry_PollFourLoadRecords(void *);
BOOL Map_PollPendingFileLoadsComplete(void)
{
    if (Map_IsInitialized() == 0) return 1;
    return FileEntry_PollFourLoadRecords(gMapControl + 0x1c8) == 0;
}
