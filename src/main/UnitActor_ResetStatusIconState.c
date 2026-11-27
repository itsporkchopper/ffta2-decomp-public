#include "types.h"
typedef struct { u8 pad[0x1b2]; u8 flag : 1; } G;
extern G data_021316ec;
extern void MI_CpuFill8(void *p, s32 v, s32 n);
void UnitActor_ResetStatusIconState(void)
{
    MI_CpuFill8(&data_021316ec, 0, 0x1b4);
    data_021316ec.flag = 1;
}
