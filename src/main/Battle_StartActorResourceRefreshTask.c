#include "types.h"
extern u32 Task_Create(u32, void *, u32, u32);
extern void func_020832b8(u32);
extern u32 data_02129a88;
void Battle_StartActorResourceRefreshTask(void)
{
    data_02129a88 = Task_Create(5, func_020832b8, 0x1000, 0xa9);
}
