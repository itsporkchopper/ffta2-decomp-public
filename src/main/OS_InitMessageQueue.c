#include "types.h"

typedef struct {
    u32 sendQueueHead, sendQueueTail, receiveQueueHead, receiveQueueTail;
    void *msgArray;
    s32 msgCount;
    s32 firstIndex;
    s32 usedCount;
} Q;

void OS_InitMessageQueue(Q *queue, void *msgArray, s32 msgCount)
{
    queue->sendQueueTail = 0;
    queue->sendQueueHead = 0;
    queue->receiveQueueTail = 0;
    queue->receiveQueueHead = 0;
    queue->msgArray = msgArray;
    queue->msgCount = msgCount;
    queue->firstIndex = 0;
    queue->usedCount = 0;
}
