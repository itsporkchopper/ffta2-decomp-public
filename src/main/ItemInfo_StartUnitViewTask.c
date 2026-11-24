#include "types.h"

extern void ItemInfo_RunUnitViewTask(void *s);
extern void Task_Create(s32 a, void *f, u32 b, u32 c);

void ItemInfo_StartUnitViewTask(void)
{
    Task_Create(3, ItemInfo_RunUnitViewTask, 0x1000, 0xbc);
}
