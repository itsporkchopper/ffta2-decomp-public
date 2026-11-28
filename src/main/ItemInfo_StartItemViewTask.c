#include "types.h"

extern void ItemInfo_RunItemViewTask(void *yieldContext);
extern void Task_Create(s32 heapId, void *taskEntryPoint, u32 stackByteCount, u32 taskId);

void ItemInfo_StartItemViewTask(void)
{
    Task_Create(3, ItemInfo_RunItemViewTask, 0x1000, 0xbc);
}
