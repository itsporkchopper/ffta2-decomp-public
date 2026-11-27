#include "types.h"
typedef struct { u8 pad[0x1b2]; u8 flag : 1; } G;
extern G gUnitActorFirstStatusIconEntryActive;
extern void MI_CpuFill8(void *p, s32 v, s32 n);
void UnitActor_ResetStatusIconState(void)
{
    MI_CpuFill8(&gUnitActorFirstStatusIconEntryActive, 0, 0x1b4);
    gUnitActorFirstStatusIconEntryActive.flag = 1;
}
