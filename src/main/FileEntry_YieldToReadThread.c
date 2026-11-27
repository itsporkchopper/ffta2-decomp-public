#include "types.h"

extern u32 gFileEntryReadThreadEnabled;
extern u8 gFileEntryReadThread[];
extern void Thread_YieldToThread(u8 *p);

void FileEntry_YieldToReadThread(void)
{
    if (gFileEntryReadThreadEnabled == 0) {
        return;
    }
    Thread_YieldToThread(gFileEntryReadThread);
}
