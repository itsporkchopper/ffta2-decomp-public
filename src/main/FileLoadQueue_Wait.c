#include "types.h"
typedef struct N { struct N *next; u8 p[0x18]; u32 task; } N;
typedef struct { N *head; u32 requests; u16 requestCount; u16 completed; } S;
typedef struct { u8 p[0xc]; void (*yield)(u32); } B;
void FileLoadQueue_Wait(S *queue, B *task)
{
    queue->completed = 0;
    if (queue->head == 0) return;
    for (;;) {
        N *request;
        u32 allComplete = 1;
        request = queue->head;
        goto c;
    l:
        if (request->task != 0) { allComplete = 0; goto d; }
        request = request->next;
    c:
        if (request != 0) goto l;
    d:
        if (allComplete != 0) break;
        task->yield(1);
    }
    queue->completed = 1;
}
