#include "types.h"

typedef struct OsThreadRecord OsThreadRecord;
struct OsThreadRecord {
    u32 context[0x64 / sizeof(u32)];
    u32 state;
    OsThreadRecord *next;
    u32 id;
    u32 priority;
    u32 profiler;
    void *waitQueue;
    OsThreadRecord *waitPrevious;
    OsThreadRecord *waitNext;
    void *mutex;
    void *mutexQueueHead;
    void *mutexQueueTail;
    u32 stackLow;
    u32 stackHigh;
    u32 stackWarningOffset;
    void *joinQueueHead;
    void *joinQueueTail;
    void *specific[3];
    void *alarmForSleep;
    void (*destructor)(void *);
    void *userParameter;
    s32 systemErrno;
};

typedef struct {
    u16 reschedulePending;
    u16 interruptDepth;
    u32 currentThread;
    u32 threadListHead;
    u32 switchCallback;
} OsThreadInfo;

typedef struct {
    u32 systemSwitchCallback;
    u32 schedulerDisableDepth;
    u32 currentThreadAddress;
    u32 initializationFlag;
    u8 reserved10[0xc];
    u32 destructorStackAddress;
    u32 threadIdCounter;
    OsThreadInfo threads;
    OsThreadRecord idleThread;
    OsThreadRecord launcherThread;
    u32 idleStack[0xc8 / sizeof(u32)];
} OsThreadRuntimeStorage;

#define OS_THREAD_OFFSET(field) ((u32)&((OsThreadRuntimeStorage *)0)->field)
typedef char OsThreadRecordSize[(sizeof(OsThreadRecord) == 0xc0) ? 1 : -1];
typedef char OsIdleThreadOffset[(OS_THREAD_OFFSET(idleThread) == 0x34) ? 1 : -1];
typedef char OsLauncherThreadOffset[(OS_THREAD_OFFSET(launcherThread) == 0xf4) ? 1 : -1];
typedef char OsIdleStackOffset[(OS_THREAD_OFFSET(idleStack) == 0x1b4) ? 1 : -1];

// linker-alias: gOsCurrentThreadPointer gOsThreadState 0x8 .bss
// linker-alias: gOsThreadInfo gOsThreadState 0x24 .bss
// linker-alias: gOsCurrentThread gOsThreadState 0x28 .bss
// linker-alias: gOsIdleThread gOsThreadState 0x34 .bss
// linker-alias: gOsLauncherThread gOsThreadState 0xf4 .bss
OsThreadRuntimeStorage gOsThreadState;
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
    gOsThreadState.launcherThread.priority = 0x10;
    gOsThreadState.launcherThread.id = zero;
    gOsThreadState.launcherThread.state = 1;
    gOsThreadState.launcherThread.next = zero;
    gOsThreadState.launcherThread.profiler = zero;
    gOsThreadState.threads.threadListHead = (u32)gOsLauncherThread;
    gOsThreadState.threads.currentThread = (u32)gOsLauncherThread;
    launcherStackByteCount = (s32)abs_00001000;
    launcherStackLowAddress = (launcherStackByteCount <= 0) ? (0x27e1380 - launcherStackByteCount) : ((u32)gOsIrqHandlerTable + 0x3f80 - (u32)abs_00000400 - launcherStackByteCount);
    gOsThreadState.launcherThread.stackHigh = (u32)gOsIrqHandlerTable + 0x3f80 - (u32)abs_00000400;
    gOsThreadState.launcherThread.stackLow = launcherStackLowAddress;
    gOsThreadState.launcherThread.stackWarningOffset = 0;
    *(u32 *)(gOsThreadState.launcherThread.stackHigh - 4) = 0xfddb597d;
    *(u32 *)gOsThreadState.launcherThread.stackLow = 0x7bf9dd5b;
    gOsThreadState.launcherThread.joinQueueTail = 0;
    gOsThreadState.launcherThread.joinQueueHead = 0;
    gOsThreadState.threads.reschedulePending = 0;
    gOsThreadState.threads.interruptDepth = 0;
    *(u32 *)0x27fffa0 = (u32)gOsThreadInfo;
    OS_SetSwitchThreadCallback(0);
    OS_CreateThread(gOsIdleThread, OSi_IdleThreadProc, 0, gOsArenaState, 0xc8, 0x1f);
    gOsThreadState.idleThread.priority = 0x20;
    gOsThreadState.idleThread.state = 1;
}
