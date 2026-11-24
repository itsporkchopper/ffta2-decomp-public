#include "types.h"
typedef struct { u8 p[0xc]; void (*yield)(u32); } S;
extern s32 FileEntry_HasFreeSlot(void);
void FileEntry_WaitForFreeSlot(S *task)
{
    for (;;) {
        if (FileEntry_HasFreeSlot() > 0) return;
        task->yield(1);
    }
}
