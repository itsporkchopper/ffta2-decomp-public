#include "types.h"
extern void MI_CpuFill8(void *, u32, u32);
void CTRDGi_InitTaskInfo(void *p) {
    MI_CpuFill8(p, 0, 0x24);
}
