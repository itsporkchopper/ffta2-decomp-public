#include "types.h"

extern u32 gCallbackQueueInitializingThread;
extern void Thread_YieldToThread(u32 a);

void CallbackQueue_YieldToInitializingThread(void)
{
    Thread_YieldToThread(gCallbackQueueInitializingThread);
}
