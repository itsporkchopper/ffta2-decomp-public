#include "types.h"

typedef struct { u16 a, b; } Pt;

typedef struct {
    u8 pad0[8];
    Pt rawCoordinatePair, rawContactValidityPair;
    u8 pad10[0x28];
    u16 requestErrorFlags;
} T;

extern T gTouchPanelSdkState;
extern void TP_WaitBusy(u32);

u32 TP_WaitRawResult(Pt *rawSampleOut)
{
    TP_WaitBusy(1);
    if (gTouchPanelSdkState.requestErrorFlags & 1) {
        return 1;
    }
    rawSampleOut[0] = gTouchPanelSdkState.rawCoordinatePair;
    rawSampleOut[1] = gTouchPanelSdkState.rawContactValidityPair;
    return 0;
}
