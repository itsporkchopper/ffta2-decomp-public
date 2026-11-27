#include "types.h"

extern void Thread_YieldToTwoThreads(void *a, void *b);
extern u8 data_02125e50[];
extern u8 data_02125f10[];

void CallbackQueue_YieldToWorkers(void)
{
    Thread_YieldToTwoThreads(data_02125e50, data_02125f10);
}
