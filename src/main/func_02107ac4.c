#include "types.h"
extern void *UiObj_Create(void *p, s32 size, void *fn, s32 z);
extern void func_021078a0(void);
void *func_02107ac4(void)
{
    return UiObj_Create(0, 0xd0, func_021078a0, 0);
}
