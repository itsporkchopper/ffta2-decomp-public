#include "types.h"

extern s32 data_02125fd0;
extern u32 data_02125fd4;
extern void Graphics_RequestBufferSwap(void);
extern void FileEntry_YieldToReadThread(void);

void Graphics_RequestSwapAndWaitForVBlankCount(s32 n)
{
    do {
        data_02125fd4 = 1;
        Graphics_RequestBufferSwap();
        FileEntry_YieldToReadThread();
    } while (n > data_02125fd0);
    data_02125fd0 = 0;
}
