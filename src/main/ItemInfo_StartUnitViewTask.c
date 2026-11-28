#include "types.h"

extern void ItemInfo_RunUnitViewTask(void *yieldContext);
extern void Task_Create(s32 heapId, void *taskEntryPoint, u32 stackByteCount, u32 taskId);

void ItemInfo_StartUnitViewTask(void)
{
    Task_Create(3, ItemInfo_RunUnitViewTask, 0x1000, 0xbc);
}
