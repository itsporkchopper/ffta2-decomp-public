#include "types.h"

extern void Thread_YieldToTwoThreads(void *a, void *b);
extern u8 gCallbackQueueFirstWorkerThread[];
extern u8 data_02125f10[];

void CallbackQueue_YieldToWorkers(void)
{
    Thread_YieldToTwoThreads(gCallbackQueueFirstWorkerThread, data_02125f10);
}
