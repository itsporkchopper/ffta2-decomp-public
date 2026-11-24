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

u32 OS_JamMessage(Q *queue, s32 message, u32 flags)
{
    u32 savedInterrupts = OS_DisableInterrupts();

    while (queue->msgCount <= queue->usedCount) {
        if (!(flags & 1)) {
            OS_RestoreInterrupts(savedInterrupts);
            return 0;
        }
        OS_SleepThread(queue);
    }
    queue->firstIndex = (queue->firstIndex + queue->msgCount - 1) % queue->msgCount;
    queue->msgArray[queue->firstIndex] = message;
    queue->usedCount++;
    OS_WakeupThread(&queue->receiveQueueHead);
    OS_RestoreInterrupts(savedInterrupts);
    return 1;
}
