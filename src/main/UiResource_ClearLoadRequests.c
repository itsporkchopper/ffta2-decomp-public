#include "types.h"
extern u8 gUiResourceLoadRequests[];
extern void MI_CpuFill8(void *, s32, s32);
void UiResource_ClearLoadRequests(void) {
    MI_CpuFill8(gUiResourceLoadRequests, 0, 0x1e0);
}
