#include "types.h"

extern u32 data_021276f4;
extern u8 data_02127634[];
extern void Thread_YieldToThread(u8 *p);

void func_0201f648(void)
{
    if (data_021276f4 == 0) {
        return;
    }
    Thread_YieldToThread(data_02127634);
}
