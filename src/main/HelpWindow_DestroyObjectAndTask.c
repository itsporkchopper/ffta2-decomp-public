#include "types.h"
extern u8 data_0211e0ec[];
extern u8 data_0211e0f4[];
extern void *data_021316a4;
extern u8 data_021316a8[];
extern void Obj_DestroyById(void *);
extern void Task_Kill(void *);
extern void MI_CpuFill8(void *, u32, u32);
void HelpWindow_DestroyObjectAndTask(void)
{
    if (*(s32 *)(data_0211e0ec + 8) != -1) Obj_DestroyById(data_0211e0f4);
    if (data_021316a4 != 0) {
        Task_Kill(data_021316a4);
        data_021316a4 = 0;
    }
    MI_CpuFill8(data_021316a8, 0, 6);
    data_0211e0ec[1] = 1;
}
