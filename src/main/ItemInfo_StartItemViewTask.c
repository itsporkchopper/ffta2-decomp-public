#include "types.h"

extern void ItemInfo_RunItemViewTask(void *s);
extern void Task_Create(s32 a, void *f, u32 b, u32 c);

void ItemInfo_StartItemViewTask(void)
{
    Task_Create(3, ItemInfo_RunItemViewTask, 0x1000, 0xbc);
}
