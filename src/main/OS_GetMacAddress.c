#include "types.h"
extern void MI_CpuCopy8(void *, u32, u32);
void OS_GetMacAddress(u32 a) {
    MI_CpuCopy8((void *)0x027ffcf4, a, 6);
}
