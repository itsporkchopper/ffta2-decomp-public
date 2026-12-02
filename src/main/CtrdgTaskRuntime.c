#include "types.h"

typedef struct CtrdgTaskInfo CtrdgTaskInfo;
struct CtrdgTaskInfo {
    u32 (*taskFunction)(CtrdgTaskInfo *);
    void (*callbackFunction)(CtrdgTaskInfo *);
    u32 result;
    u8 taskParameters[0x16];
    u8 busy;
    u8 reserved;
};

typedef struct {
    u8 threadStorage[0xc0];
    CtrdgTaskInfo *pendingTask;
    CtrdgTaskInfo endTask;
} CtrdgTaskWork;

typedef struct {
    CtrdgTaskWork *taskWork;
    CtrdgTaskInfo taskInfo;
    u64 workerStack[0x400 / sizeof(u64)];
} CtrdgTaskRuntimeStorage;

#define CTRDG_OFFSET(type, field) ((u32)&((type *)0)->field)
typedef char CtrdgTaskInfoSize[(sizeof(CtrdgTaskInfo) == 0x24) ? 1 : -1];
typedef char CtrdgTaskWorkSize[(sizeof(CtrdgTaskWork) == 0xe8) ? 1 : -1];
typedef char CtrdgWorkerStackStart[(CTRDG_OFFSET(CtrdgTaskRuntimeStorage, workerStack) == 0x28) ? 1 : -1];

// The autoload descriptors occupy these addresses before the CRT clears BSS.
// Both ROM-payload labels are interior to the worker stack at runtime.
// linker-alias: gCtrdgTaskInfo gCtrdgTaskWorkPointer 4 .bss
// linker-alias: gCrtAutoloadSectionTable gCtrdgTaskWorkPointer 0xf8 .bss
// linker-alias: gCrtAutoloadSectionTableEndAnchor gCtrdgTaskWorkPointer 0x110 .bss
__declspec(align(8)) CtrdgTaskRuntimeStorage gCtrdgTaskWorkPointer;
extern CtrdgTaskInfo gCtrdgTaskInfo;

extern u8 gMslErrno[];
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void CTRDGi_InitTaskInfo(void *);
extern void CTRDGi_TaskThread(CtrdgTaskWork *);
extern void OS_CreateThread(void *, void *, void *, void *, u32, u32);
extern void OS_WakeupThreadDirect(void *);
void CTRDGi_InitTaskThread(CtrdgTaskWork *taskWork) {
    u32 irq = OS_DisableInterrupts();
    if (gCtrdgTaskWorkPointer.taskWork == 0) {
        gCtrdgTaskWorkPointer.taskWork = taskWork;
        CTRDGi_InitTaskInfo((u8 *)taskWork + 0xc4);
        CTRDGi_InitTaskInfo(&gCtrdgTaskInfo);
        taskWork->pendingTask = 0;
        OS_CreateThread(taskWork, (void *)CTRDGi_TaskThread, taskWork, gMslErrno, 0x400, 0x14);
        OS_WakeupThreadDirect(taskWork);
    }
    OS_RestoreInterrupts(irq);
}

extern void MI_CpuFill8(void *, u32, u32);
void CTRDGi_InitTaskInfo(void *taskInfo) {
    MI_CpuFill8(taskInfo, 0, 0x24);
}

#pragma opt_common_subs off
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32 s);
extern void OS_SleepThread(u32 n);
extern void OS_ExitThread(void);

void CTRDGi_TaskThread(CtrdgTaskWork *self)
{
    CtrdgTaskInfo req;
    u32 savedInterrupts;
    void (*callback)(CtrdgTaskInfo *);
    for (;;) {
        MI_CpuFill8(&req, 0, 0x24);
        savedInterrupts = OS_DisableInterrupts();
        if (self->pendingTask == 0) {
            do {
                OS_SleepThread(0);
            } while (self->pendingTask == 0);
        }
        req = *self->pendingTask;
        OS_RestoreInterrupts(savedInterrupts);
        if (req.taskFunction != 0) {
            req.result = req.taskFunction(&req);
        }
        savedInterrupts = OS_DisableInterrupts();
        callback = req.callbackFunction;
        gCtrdgTaskWorkPointer.taskInfo.busy = 0;
        if (callback != 0) {
            callback(&req);
        }
        if (gCtrdgTaskWorkPointer.taskWork == 0) break;
        self->pendingTask = 0;
        OS_RestoreInterrupts(savedInterrupts);
    }
    OS_ExitThread();
}
