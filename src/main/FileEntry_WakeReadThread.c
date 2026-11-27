#include "types.h"

extern u32 gFileEntryReadThreadEnabled;
extern u8 gFileEntryReadThread[];
extern void OS_WakeupThreadDirect(u8 *p);

void FileEntry_WakeReadThread(void)
{
    if (gFileEntryReadThreadEnabled == 0) {
        return;
    }
    OS_WakeupThreadDirect(gFileEntryReadThread);
}
