#include "types.h"

typedef struct {
    u8 pad[0x1c];
    s32 glyphTextureAddress;
    u8 pad2[0x38 - 0x20];
} TextLineListEntry;

typedef struct {
    u32 f0;
    u32 entryCount;
    u32 *drawTask;
    u8 padc[0x1c - 0xc];
    TextLineListEntry e[1];
} TextLineList;

extern u32 Text_GetLineListBufferSize(u32 n);
extern void MI_CpuFill8(void *p, s32 v, u32 n);
extern u32 *Task_Create(void *heapId, void *entryPoint, s32 stackByteCount, s32 taskId);
extern void Text_DrawLineListTask(void *);

void Text_InitLineList(TextLineList *lineList, u32 entryCount, void *taskHeapId)
{
    u32 i;
    MI_CpuFill8(lineList, 0, Text_GetLineListBufferSize(entryCount));
    lineList->entryCount = entryCount;
    lineList->drawTask = Task_Create(taskHeapId, Text_DrawLineListTask, 0, 0xb9);
    lineList->drawTask[2] = (u32)lineList;
    i = 0;
    goto cond;
body:
    *(s32 *)((u8 *)lineList + i * 0x38 + 0x1c) = -1;
    i = (u16)(i + 1);
cond:
    if (i < entryCount) goto body;
}
