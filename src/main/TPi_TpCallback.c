#include "types.h"

typedef struct { u16 a, b; } Pt;

typedef struct {
    u32 x : 12;
    u32 y : 12;
    u32 t : 1;
    u32 v : 2;
} B;

typedef union {
    Pt p;
    B b;
} U;

typedef struct {
    u16 x, y, t, v;
} E;

typedef struct {
    u16 f0;
    u16 pad2;
    void (*cb)(u32, u32, u32);
    u16 f8, fa, fc, fe;
    u16 f10;
    u16 pad12;
    E *f14;
    u16 f18;
    u8 pad1a[0x1c];
    u16 f36, f38, f3a;
} T;

extern T gTouchPanelSdkState;
extern void OS_Terminate(void);

void TPi_TpCallback(u32 tag, u32 data, u32 err)
{
    u16 d = data;
    u32 cmd = (u32)((d & 0x7f00) << 8) >> 16;
    u32 v;
    U u1;
    U u2;
    if (err != 0) {
        gTouchPanelSdkState.f38 |= 1 << cmd;
        if (gTouchPanelSdkState.cb != 0) {
            gTouchPanelSdkState.cb(cmd, 4, 0);
        }
        return;
    }
    if (cmd == 0x10) {
        u16 i;
        E *e;
        u32 x, y, t, w;
        gTouchPanelSdkState.f10++;
        if (gTouchPanelSdkState.f10 >= gTouchPanelSdkState.f18) {
            gTouchPanelSdkState.f10 = 0;
        }
        u1.p = *(Pt *)0x27fffaa;
        i = gTouchPanelSdkState.f10;
        e = &gTouchPanelSdkState.f14[i];
        e->x = u1.b.x;
        e->y = u1.b.y;
        e->t = (u8)u1.b.t;
        e->v = (u8)u1.b.v;
        if (gTouchPanelSdkState.cb != 0) {
            gTouchPanelSdkState.cb(cmd, 0, gTouchPanelSdkState.f10 & 0xff);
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
            u2.p = *(Pt *)0x27fffaa;
            gTouchPanelSdkState.f8 = u2.b.x;
            gTouchPanelSdkState.fa = u2.b.y;
            gTouchPanelSdkState.fc = (u8)u2.b.t;
            gTouchPanelSdkState.fe = (u8)u2.b.v;
            gTouchPanelSdkState.f36 = 0;
            break;
        case 1:
            gTouchPanelSdkState.f36 = 2;
            break;
        case 2:
            gTouchPanelSdkState.f36 = 0;
            break;
        }
        gTouchPanelSdkState.f3a &= ~(1 << cmd);
        if (gTouchPanelSdkState.cb != 0) {
            gTouchPanelSdkState.cb(cmd, 0, 0);
        }
        return;
    case 4:
        v = 3;
        break;
    case 2:
        v = 1;
        break;
    case 3:
        v = 2;
        break;
    default:
        goto def;
    }
    gTouchPanelSdkState.f38 |= 1 << cmd;
    gTouchPanelSdkState.f3a &= ~(1 << cmd);
    if (gTouchPanelSdkState.cb != 0) {
        gTouchPanelSdkState.cb(cmd, (u8)v, 0);
    }
    return;
def:
    OS_Terminate();
}
