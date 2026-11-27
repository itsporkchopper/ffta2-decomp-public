#include "types.h"

extern s32 gCallbackQueueVBlankCount;
extern u32 gSystemVBlankDeferredWorkRequested;
extern void Graphics_RequestBufferSwap(void);
extern void FileEntry_YieldToReadThread(void);

void Graphics_RequestSwapAndWaitForVBlankCount(s32 n)
{
    do {
        gSystemVBlankDeferredWorkRequested = 1;
        Graphics_RequestBufferSwap();
        FileEntry_YieldToReadThread();
    } while (n > gCallbackQueueVBlankCount);
    gCallbackQueueVBlankCount = 0;
}
