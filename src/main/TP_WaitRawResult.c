#include "types.h"

typedef struct { u16 a, b; } Pt;

typedef struct {
    u8 pad0[8];
    Pt p0, p1;
    u8 pad10[0x28];
    u16 f38;
} T;

extern T gTouchPanelSdkState;
extern void TP_WaitBusy(u32);

u32 TP_WaitRawResult(Pt *out)
{
    TP_WaitBusy(1);
    if (gTouchPanelSdkState.f38 & 1) {
        return 1;
    }
    out[0] = gTouchPanelSdkState.p0;
    out[1] = gTouchPanelSdkState.p1;
    return 0;
}
