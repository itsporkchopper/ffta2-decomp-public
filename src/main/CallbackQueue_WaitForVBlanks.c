#include "types.h"

extern s32 gCallbackQueueVBlankCount;
extern u32 data_02125fd4;
extern void FileEntry_YieldToReadThread(void);

void CallbackQueue_WaitForVBlanks(s32 n)
{
    do {
        data_02125fd4 = 1;
        FileEntry_YieldToReadThread();
    } while (n > gCallbackQueueVBlankCount);
    gCallbackQueueVBlankCount = 0;
}
