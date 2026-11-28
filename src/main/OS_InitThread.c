#include "types.h"

typedef struct {
    u32 cb0;
    u32 pad4;
    u32 currentThreadAddress;
    u32 initializationFlag;
    u8 pad10[0x14];
    u16 f24;
    u16 f26;
    u32 currentThread;
    u32 threadListHead;
    u8 pad30[0x68];
    u32 idleThreadState;
    u8 pad9c[8];
    u32 idleThreadPriority;
    u8 padA8[0xb0];
    u32 launcherThreadState;
    u32 launcherThreadNext;
    u32 launcherThreadId;
    u32 launcherThreadPriority;
    u32 f168;
    u8 pad16c[0x18];
    u32 launcherStackLowAddress;
    u32 launcherStackHighAddress;
    u32 launcherStackWarningOffset;
    u32 launcherJoinQueueHead;
    u32 launcherJoinQueueTail;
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
    s32 launcherStackByteCount;
    u32 zero;
    u32 launcherStackLowAddress;

    if (gOsThreadState.initializationFlag != 0) {
        return;
    }
    zero = 0;
    gOsThreadState.initializationFlag = 1;
    gOsThreadState.currentThreadAddress = (u32)gOsCurrentThread;
    gOsThreadState.launcherThreadPriority = 0x10;
    gOsThreadState.launcherThreadId = zero;
    gOsThreadState.launcherThreadState = 1;
    gOsThreadState.launcherThreadNext = zero;
    gOsThreadState.f168 = zero;
    gOsThreadState.threadListHead = (u32)gOsLauncherThread;
    gOsThreadState.currentThread = (u32)gOsLauncherThread;
    launcherStackByteCount = (s32)abs_00001000;
    launcherStackLowAddress = (launcherStackByteCount <= 0) ? (0x27e1380 - launcherStackByteCount) : ((u32)gOsIrqHandlerTable + 0x3f80 - (u32)abs_00000400 - launcherStackByteCount);
    gOsThreadState.launcherStackHighAddress = (u32)gOsIrqHandlerTable + 0x3f80 - (u32)abs_00000400;
    gOsThreadState.launcherStackLowAddress = launcherStackLowAddress;
    gOsThreadState.launcherStackWarningOffset = 0;
    *(u32 *)(gOsThreadState.launcherStackHighAddress - 4) = 0xfddb597d;
    *(u32 *)gOsThreadState.launcherStackLowAddress = 0x7bf9dd5b;
    gOsThreadState.launcherJoinQueueTail = 0;
    gOsThreadState.launcherJoinQueueHead = 0;
    gOsThreadState.f24 = 0;
    gOsThreadState.f26 = 0;
    *(u32 *)0x27fffa0 = (u32)gOsThreadInfo;
    OS_SetSwitchThreadCallback(0);
    OS_CreateThread(gOsIdleThread, OSi_IdleThreadProc, 0, gOsArenaState, 0xc8, 0x1f);
    gOsThreadState.idleThreadPriority = 0x20;
    gOsThreadState.idleThreadState = 1;
}
