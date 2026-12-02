#include "types.h"
typedef struct { u8 pad[0x3a]; vu16 busyRequestFlags; } TouchPanelSdkState;
extern TouchPanelSdkState gTouchPanelSdkState;
void TP_WaitBusy(u32 requestMask)
{
    while (gTouchPanelSdkState.busyRequestFlags & requestMask) {}
}
