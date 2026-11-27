#include "types.h"

extern s32 data_02125fd0;
extern u32 data_02125fd4;
extern void func_ov000_01ffb51c(void);
extern void FileEntry_YieldToReadThread(void);

void func_0201e25c(s32 n)
{
    do {
        data_02125fd4 = 1;
        func_ov000_01ffb51c();
        FileEntry_YieldToReadThread();
    } while (n > data_02125fd0);
    data_02125fd0 = 0;
}
