#include "types.h"

extern s32 data_02125fd0;
extern u32 data_02125fd4;
extern void FileEntry_YieldToReadThread(void);

void func_0201e21c(s32 n)
{
    do {
        data_02125fd4 = 1;
        FileEntry_YieldToReadThread();
    } while (n > data_02125fd0);
    data_02125fd0 = 0;
}
