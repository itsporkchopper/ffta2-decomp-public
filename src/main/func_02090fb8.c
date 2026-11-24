#include "types.h"
extern void *data_0212eec8;
extern void *Mem_AllocFromHeap();
extern void MI_CpuFill8();
extern void func_02091340();
extern s32 Scene_GetCurrentId();
extern void func_02091324();
void func_02090fb8(void)
{
    if (data_0212eec8 != 0) return;
    data_0212eec8 = Mem_AllocFromHeap(2, 0x49c, 2, 1);
    MI_CpuFill8(data_0212eec8, 0, 0x49c);
    func_02091340();
    func_02091324(Scene_GetCurrentId());
}
