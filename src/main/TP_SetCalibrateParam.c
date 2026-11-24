#include "types.h"

typedef struct {
    u8 pad0[0x1c];
    s32 f1c, f20, f24, f28, f2c, f30;
    u16 f34;
} T;

typedef struct { s16 a, b, c, d; } P;

extern T gTouchPanelSdkState;
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);

static inline void setdiv(u32 n, u32 d)
{
    *(vu16 *)0x4000280 = 0;
    *(vu32 *)0x4000290 = n;
    *(volatile u64 *)0x4000298 = d;
}
static inline void waitdiv(void)
{
    while (*(vu16 *)0x4000280 & 0x8000) {
    }
}
static inline s32 divres(void)
{
    waitdiv();
    return *(volatile s32 *)0x40002a0;
}
void TP_SetCalibrateParam(P *p)
{
    u32 s;
    if (p == 0) {
        gTouchPanelSdkState.f34 = 0;
        return;
    }
    s = OS_DisableInterrupts();
    if (p->c != 0) {
        setdiv(0x10000000, (u32)p->c);
        gTouchPanelSdkState.f1c = p->a;
        gTouchPanelSdkState.f20 = p->c;
        gTouchPanelSdkState.f24 = divres();
    } else {
        gTouchPanelSdkState.f1c = 0;
        gTouchPanelSdkState.f20 = 0;
        gTouchPanelSdkState.f24 = 0;
    }
    if (p->d != 0) {
        setdiv(0x10000000, (u32)p->d);
        gTouchPanelSdkState.f28 = p->b;
        gTouchPanelSdkState.f2c = p->d;
        gTouchPanelSdkState.f30 = divres();
    } else {
        gTouchPanelSdkState.f28 = 0;
        gTouchPanelSdkState.f2c = 0;
        gTouchPanelSdkState.f30 = 0;
    }
    OS_RestoreInterrupts(s);
    gTouchPanelSdkState.f34 = 1;
}
