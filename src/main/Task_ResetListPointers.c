#include "types.h"

extern u32 gTaskListHead;
extern u32 gCurrentTask;

void Task_ResetListPointers(void)
{
    gTaskListHead = 0;
    gCurrentTask = 0;
}
