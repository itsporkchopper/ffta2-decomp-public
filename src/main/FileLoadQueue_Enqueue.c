#include "types.h"
typedef struct { u8 p0[0x10]; u32 path; u8 p1[8]; u32 task; u32 onLoaded; u32 userData; } FileLoadRequest;
typedef struct { u32 head; FileLoadRequest *requests; u16 requestCount; u16 completed; } FileLoadQueue;
extern void FileLoadQueue_ReadTask(void);
extern FileLoadRequest *Task_Create(u32 heapId, void (*entryPoint)(void), u32 stackByteCount, s32 taskId);
extern u32 List_Append(u32 a, FileLoadRequest *node);
#pragma opt_strength_reduction off
void FileLoadQueue_Enqueue(FileLoadQueue *queue, u32 path, u32 onLoaded, u32 userData, s16 priority, u32 stackSize)
{
    s32 i = 0;
    goto cond;
body:
    {
        FileLoadRequest *request = (FileLoadRequest *)((u8 *)queue->requests + i * 0x28);
        if (request->path == 0) {
            FileLoadRequest *task;
            request->path = path;
            request->onLoaded = onLoaded;
            request->userData = userData;
            task = Task_Create(5, FileLoadQueue_ReadTask, stackSize, priority);
            request->task = (u32)task;
            *(FileLoadRequest **)((u8 *)task + 8) = request;
            queue->head = List_Append(queue->head, request);
            return;
        }
        i++;
    }
cond:
    if (i < ((volatile FileLoadQueue *)queue)->requestCount) goto body;
}
#pragma opt_strength_reduction reset
