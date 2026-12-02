#include "types.h"
extern void UiWindow_InitializeResourceRequestDisplay(void *);
extern void UiObj_ShowTree(void *);
typedef struct { u8 pad0[0x78]; u32 f78; u8 pad1[0x2c]; u32 fa8; } X;
void UiWindow_ShowRequestTree(X *requestWindow) {
    u32 v = requestWindow->fa8;
    if (((s32)(v << 23) >> 31) == 0) {
        requestWindow->fa8 |= 0x80;
    } else {
        UiWindow_InitializeResourceRequestDisplay(requestWindow);
    }
    if (requestWindow != 0) requestWindow->f78 &= ~0x80;
    UiObj_ShowTree(requestWindow);
}
