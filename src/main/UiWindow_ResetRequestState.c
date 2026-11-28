#include "types.h"

typedef struct UiWindowResetRequestStatePrefixView {
    u8 pad0[0x7c];
    u32 requestOwnerAddress;
    u8 requestKind, layoutId, relativePolygonIdOverride, f83;
    u8 pad84[0x14];
    u32 layoutResource;
    u32 f9c;
    u8 fa0, fa1, fa2, requestLifecycleState;
    u32 fa4;
    u32 fa8;
} UiWindowResetRequestStatePrefixView;

extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);

void UiWindow_ResetRequestState(UiWindowResetRequestStatePrefixView *requestWindow)
{
    requestWindow->requestOwnerAddress = 0;
    requestWindow->requestKind = 0xff;
    requestWindow->layoutId = 0xff;
    requestWindow->layoutResource = 0;
    MI_CpuFill8((u8 *)requestWindow + 0x88, 0, 0x10);
    requestWindow->f9c = 0;
    requestWindow->fa0 = 0;
    requestWindow->fa1 = 0;
    requestWindow->fa2 = 0;
    requestWindow->requestLifecycleState = 0;
    requestWindow->fa4 = 0;
    requestWindow->fa8 = 0;
    requestWindow->relativePolygonIdOverride = 0xff;
}
