#include "types.h"

typedef struct {
    u32 f0;
    u32 entryCount;
    u32 drawTask;
} TextLineList;

extern u32 Text_GetLineListBufferSize(u32 n);
extern void MI_CpuFill8(void *p, s32 v, u32 n);
extern void Task_Kill(u32 task);
extern void Heap_FreeById(s32 heapIndex, void *address);

void Text_ReleaseLineList(TextLineList *lineList)
{
    u32 entryCount;
    u32 i;
    if (lineList->drawTask != 0) {
        Task_Kill(lineList->drawTask);
        lineList->drawTask = 0;
    }
    i = 0;
    entryCount = (u16)lineList->entryCount;
    goto cond;
body:
    {
        u32 entryOffset = i * 0x38;
        if (*(s32 *)((u8 *)lineList + 0x1c + entryOffset) != -1) {
            Heap_FreeById(1, (u8 *)lineList + 0x1c + entryOffset);
        }
    }
    i = (u16)(i + 1);
cond:
    if (i < entryCount) goto body;
    MI_CpuFill8(lineList, 0, Text_GetLineListBufferSize(entryCount));
    lineList->entryCount = entryCount;
}
