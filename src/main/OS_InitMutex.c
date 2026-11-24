#include "types.h"

typedef struct { u32 waitQueueHead, waitQueueTail, ownerThread, lockCount; } M;

void OS_InitMutex(M *mutex)
{
    u32 zero = 0;
    mutex->waitQueueTail = zero;
    mutex->waitQueueHead = zero;
    mutex->ownerThread = zero;
    mutex->lockCount = zero;
}
