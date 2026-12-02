#include "types.h"
typedef struct { u32 head; u32 requests; u16 requestCount; u16 completed; } FileLoadQueue;
void FileLoadQueue_Init(FileLoadQueue *queue, u32 requests, u16 requestCount)
{
    queue->head = 0;
    queue->requests = requests;
    queue->requestCount = requestCount;
    queue->completed = 0;
}
