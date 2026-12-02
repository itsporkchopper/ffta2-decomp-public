#include "types.h"

typedef struct { u16 a, b; } TouchPanelRawWords;

typedef struct {
    u32 x : 12;
    u32 y : 12;
    u32 contact : 1;
    u32 validity : 2;
} TouchPanelRawBits;

typedef union {
    TouchPanelRawWords p;
    TouchPanelRawBits b;
} TouchPanelRawSample;

typedef struct {
    u16 x, y, contact, validity;
} TouchPanelSample;

typedef struct {
    u16 initialized;
    u16 pad2;
    void (*callback)(u32, u32, u32);
    u16 rawX, rawY, rawContact, rawValidity;
    u16 sampleRingIndex;
    u16 pad12;
    TouchPanelSample *sampleRing;
    u16 sampleRingCapacity;
    u8 pad1a[0x1c];
    u16 f36, requestErrorFlags, busyRequestFlags;
} TouchPanelSdkState;

extern TouchPanelSdkState gTouchPanelSdkState;
extern void OS_Terminate(void);

void TPi_TpCallback(u32 tag, u32 data, u32 err)
{
    u16 d = data;
    u32 cmd = (u32)((d & 0x7f00) << 8) >> 16;
    u32 resultCode;
    TouchPanelRawSample ringRawSample;
    TouchPanelRawSample latestRawSample;
    if (err != 0) {
        gTouchPanelSdkState.requestErrorFlags |= 1 << cmd;
        if (gTouchPanelSdkState.callback != 0) {
            gTouchPanelSdkState.callback(cmd, 4, 0);
        }
        return;
    }
    if (cmd == 0x10) {
        u16 ringIndex;
        TouchPanelSample *ringEntry;
        u32 x, y, t, w;
        gTouchPanelSdkState.sampleRingIndex++;
        if (gTouchPanelSdkState.sampleRingIndex >= gTouchPanelSdkState.sampleRingCapacity) {
            gTouchPanelSdkState.sampleRingIndex = 0;
        }
        ringRawSample.p = *(TouchPanelRawWords *)0x27fffaa;
        ringIndex = gTouchPanelSdkState.sampleRingIndex;
        ringEntry = &gTouchPanelSdkState.sampleRing[ringIndex];
        ringEntry->x = ringRawSample.b.x;
        ringEntry->y = ringRawSample.b.y;
        ringEntry->contact = (u8)ringRawSample.b.contact;
        ringEntry->validity = (u8)ringRawSample.b.validity;
        if (gTouchPanelSdkState.callback != 0) {
            gTouchPanelSdkState.callback(cmd, 0, gTouchPanelSdkState.sampleRingIndex & 0xff);
        }
        return;
    }
    if (!(data & 0x1000000)) {
        return;
    }
    switch (d & 0xff) {
    case 0:
        switch (cmd) {
        case 0:
            latestRawSample.p = *(TouchPanelRawWords *)0x27fffaa;
            gTouchPanelSdkState.rawX = latestRawSample.b.x;
            gTouchPanelSdkState.rawY = latestRawSample.b.y;
            gTouchPanelSdkState.rawContact = (u8)latestRawSample.b.contact;
            gTouchPanelSdkState.rawValidity = (u8)latestRawSample.b.validity;
            gTouchPanelSdkState.f36 = 0;
            break;
        case 1:
            gTouchPanelSdkState.f36 = 2;
            break;
        case 2:
            gTouchPanelSdkState.f36 = 0;
            break;
        }
        gTouchPanelSdkState.busyRequestFlags &= ~(1 << cmd);
        if (gTouchPanelSdkState.callback != 0) {
            gTouchPanelSdkState.callback(cmd, 0, 0);
        }
        return;
    case 4:
        resultCode = 3;
        break;
    case 2:
        resultCode = 1;
        break;
    case 3:
        resultCode = 2;
        break;
    default:
        goto def;
    }
    gTouchPanelSdkState.requestErrorFlags |= 1 << cmd;
    gTouchPanelSdkState.busyRequestFlags &= ~(1 << cmd);
    if (gTouchPanelSdkState.callback != 0) {
        gTouchPanelSdkState.callback(cmd, (u8)resultCode, 0);
    }
    return;
def:
    OS_Terminate();
}
