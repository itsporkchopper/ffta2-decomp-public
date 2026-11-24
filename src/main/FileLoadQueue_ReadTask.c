#include "types.h"
typedef struct Q Q;
typedef struct { u8 p0[8]; Q *request; } S;
struct Q { u8 p0[0x10]; u32 path; u32 data; u8 fileSize[4]; u32 task; void (*onLoaded)(Q *, S *); };
extern u32 File_ReadAllocated(u32 a, void *b, S *c, u32 d);
void FileLoadQueue_ReadTask(S *task)
{
    Q *request = task->request;
    request->data = File_ReadAllocated(request->path, request->fileSize, task, 1);
    if (request->onLoaded) request->onLoaded(request, task);
    request->task = 0;
}
