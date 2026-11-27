#include "types.h"

extern u32 data_02125e4c;
extern void Thread_YieldToThread(u32 a);

void func_0201e204(void)
{
    Thread_YieldToThread(data_02125e4c);
}
