#include "types.h"
typedef struct { u8 p[0xc]; void (*yield)(u32); } S;
extern s32 FileEntry_IsDone(u32 entry);
void File_WaitForRead(u32 fileEntry, S *task)
{
    for (;;) {
        if (FileEntry_IsDone(fileEntry) != 0) return;
        task->yield(1);
    }
}
