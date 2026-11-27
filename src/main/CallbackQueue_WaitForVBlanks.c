#include "types.h"

extern s32 gCallbackQueueVBlankCount;
extern u32 gSystemVBlankDeferredWorkRequested;
extern void FileEntry_YieldToReadThread(void);

void CallbackQueue_WaitForVBlanks(s32 n)
{
    do {
        gSystemVBlankDeferredWorkRequested = 1;
        FileEntry_YieldToReadThread();
    } while (n > gCallbackQueueVBlankCount);
    gCallbackQueueVBlankCount = 0;
}
