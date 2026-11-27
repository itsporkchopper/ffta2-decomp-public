#include "types.h"

typedef struct {
    u32 cb0;
    u32 pad4;
    u32 f8;
    u32 fc;
    u8 pad10[0x14];
    u16 f24;
    u16 f26;
    u32 f28;
    u32 f2c;
    u8 pad30[0x68];
    u32 f98;
    u8 pad9c[8];
    u32 fa4;
    u8 padA8[0xb0];
    u32 f158;
    u32 f15c;
    u32 f160;
    u32 f164;
    u32 f168;
    u8 pad16c[0x18];
    u32 f184;
    u32 f188;
    u32 f18c;
    u32 f190;
    u32 f194;
} G;

extern G gOsThreadState;
extern u8 gOsCurrentThread[];
extern u8 gOsLauncherThread[];
extern u8 gOsThreadInfo[];
extern u8 gOsIdleThread[];
extern u8 gOsArenaState[];
extern u8 gOsIrqHandlerTable[];
extern char abs_00001000[];
extern char abs_00000400[];

extern u32 OS_SetSwitchThreadCallback(u32);
extern void OSi_IdleThreadProc(void);
extern void OS_CreateThread(void *, void *, u32, void *, u32, u32);

void OS_InitThread(void)
{
    s32 sz;
    u32 zero;
    u32 stackLo;

    if (gOsThreadState.fc != 0) {
        return;
    }
    zero = 0;
    gOsThreadState.fc = 1;
    gOsThreadState.f8 = (u32)gOsCurrentThread;
    gOsThreadState.f164 = 0x10;
    gOsThreadState.f160 = zero;
    gOsThreadState.f158 = 1;
    gOsThreadState.f15c = zero;
    gOsThreadState.f168 = zero;
    gOsThreadState.f2c = (u32)gOsLauncherThread;
    gOsThreadState.f28 = (u32)gOsLauncherThread;
    sz = (s32)abs_00001000;
    stackLo = (sz <= 0) ? (0x27e1380 - sz) : ((u32)gOsIrqHandlerTable + 0x3f80 - (u32)abs_00000400 - sz);
    gOsThreadState.f188 = (u32)gOsIrqHandlerTable + 0x3f80 - (u32)abs_00000400;
    gOsThreadState.f184 = stackLo;
    gOsThreadState.f18c = 0;
    *(u32 *)(gOsThreadState.f188 - 4) = 0xfddb597d;
    *(u32 *)gOsThreadState.f184 = 0x7bf9dd5b;
    gOsThreadState.f194 = 0;
    gOsThreadState.f190 = 0;
    gOsThreadState.f24 = 0;
    gOsThreadState.f26 = 0;
    *(u32 *)0x27fffa0 = (u32)gOsThreadInfo;
    OS_SetSwitchThreadCallback(0);
    OS_CreateThread(gOsIdleThread, OSi_IdleThreadProc, 0, gOsArenaState, 0xc8, 0x1f);
    gOsThreadState.fa4 = 0x20;
    gOsThreadState.f98 = 1;
}
