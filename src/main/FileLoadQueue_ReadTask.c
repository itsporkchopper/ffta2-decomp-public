#include "types.h"
typedef struct FileLoadRequest FileLoadRequest;
typedef struct { u8 p0[8]; FileLoadRequest *request; } FileLoadTaskView;
struct FileLoadRequest { u8 p0[0x10]; u32 path; u32 data; u8 fileSize[4]; u32 task; void (*onLoaded)(FileLoadRequest *, FileLoadTaskView *); };
extern u32 File_ReadAllocated(u32 path, void *byteCountOut, FileLoadTaskView *task, u32 allocateFromHeap5);
void FileLoadQueue_ReadTask(FileLoadTaskView *task)
{
    FileLoadRequest *request = task->request;
    request->data = File_ReadAllocated(request->path, request->fileSize, task, 1);
    if (request->onLoaded) request->onLoaded(request, task);
    request->task = 0;
}
