#include "types.h"
extern void MI_CpuFill8(void *, s32, s32);
void UiDsl_InitLoadDescriptor(void *descriptor) {
    MI_CpuFill8(descriptor, 0, 0xc);
}
