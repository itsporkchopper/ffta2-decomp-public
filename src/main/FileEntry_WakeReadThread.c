#include "types.h"

extern u32 data_021276f4;
extern u8 data_02127634[];
extern void OS_WakeupThreadDirect(u8 *p);

void FileEntry_WakeReadThread(void)
{
    if (data_021276f4 == 0) {
        return;
    }
    OS_WakeupThreadDirect(data_02127634);
}
