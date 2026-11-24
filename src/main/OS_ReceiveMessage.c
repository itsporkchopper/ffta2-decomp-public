#include "types.h"

typedef struct {
    u32 sendQueueHead, sendQueueTail;
    u32 receiveQueueHead, receiveQueueTail;
    s32 *msgArray;
    s32 msgCount;
    s32 firstIndex;
    s32 usedCount;
} Q;

extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void OS_SleepThread(void *);
extern void OS_WakeupThread(void *);

u32 OS_ReceiveMessage(Q *queue, s32 *messageOut, u32 flags)
{
    u32 savedInterrupts = OS_DisableInterrupts();

    while (queue->usedCount == 0) {
        if (!(flags & 1)) {
            OS_RestoreInterrupts(savedInterrupts);
            return 0;
        }
        OS_SleepThread(&queue->receiveQueueHead);
    }
    if (messageOut != 0) {
        *messageOut = queue->msgArray[queue->firstIndex];
    }
    queue->firstIndex = (queue->firstIndex + 1) % queue->msgCount;
    queue->usedCount--;
    OS_WakeupThread(queue);
    OS_RestoreInterrupts(savedInterrupts);
    return 1;
}
