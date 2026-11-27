#include "types.h"

extern void Thread_YieldToTwoThreads(void *a, void *b);
extern u8 gCallbackQueueFirstWorkerThread[];
extern u8 gCallbackQueueSecondWorkerThread[];

void CallbackQueue_YieldToWorkers(void)
{
    Thread_YieldToTwoThreads(gCallbackQueueFirstWorkerThread, gCallbackQueueSecondWorkerThread);
}
