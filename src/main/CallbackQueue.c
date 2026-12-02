#include "types.h"

typedef void (*CallbackQueueFunction)(u32 argument);

typedef union {
    u32 encodedHandle;
    struct {
        u32 valid : 1;
        u32 bankIndex : 2;
        u32 recordIndex : 5;
        u32 sequence : 24;
    } fields;
} CallbackQueueRecordHandle;

typedef struct {
    CallbackQueueFunction callback;
    CallbackQueueFunction completionCallback;
    u32 argument;
    CallbackQueueRecordHandle handle;
} CallbackQueueEntry;

typedef struct {
    s32 headIndex;
    s32 sequenceCounter;
    CallbackQueueEntry entries[32];
} CallbackQueueBank;

typedef struct {
    u32 words[0xc0 / sizeof(u32)];
} CallbackQueueThreadStorage;

typedef struct {
    u32 encodedHandle;
    u32 opaque[3];
} CallbackQueueHandle;

// linker-alias: gCallbackQueueFirstSequenceCounter gCallbackQueueFirstHeadIndex 0x4 .bss
// linker-alias: gCallbackQueueRecordsAndSecondHeaderStorage gCallbackQueueFirstHeadIndex 0x8 .bss
// linker-alias: gCallbackQueueSecondWorkerThread gCallbackQueueFirstWorkerThread 0xc0 .bss
extern CallbackQueueBank gCallbackQueueFirstHeadIndex[2];
extern CallbackQueueThreadStorage gCallbackQueueFirstWorkerThread[2];
extern CallbackQueueThreadStorage gCallbackQueueSecondWorkerThread;
extern void *gCallbackQueueInitializingThread;
extern s32 gCallbackQueueVBlankCount;

extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32 s);
extern void OS_SleepThread(u32 n);

void CallbackQueue_ThreadMain(s32 bankIndex)
{
    CallbackQueueBank *bank = &gCallbackQueueFirstHeadIndex[bankIndex];
    CallbackQueueEntry *entry;
    s32 headIndex;
    s32 processedEntryCount;
    u32 interruptState;
    for (;;) {
        processedEntryCount = 0;
        goto cond;
body:
        headIndex = bank->headIndex;
        entry = &bank->entries[headIndex];
        if (entry->callback == 0) goto L80;
        entry->callback(entry->argument);
        interruptState = OS_DisableInterrupts();
        if (entry->completionCallback != 0) {
            entry->completionCallback(entry->argument);
        }
        bank->headIndex = (headIndex + 1) % 32;
        entry->callback = 0;
        OS_RestoreInterrupts(interruptState);
        processedEntryCount++;
cond:
        if (processedEntryCount < 0x20) goto body;
L80:
        OS_SleepThread(0);
    }
}

extern void Thread_YieldToTwoThreads(void *a, void *b);

void CallbackQueue_YieldToWorkers(void)
{
    Thread_YieldToTwoThreads(gCallbackQueueFirstWorkerThread, &gCallbackQueueSecondWorkerThread);
}

#pragma push
#pragma opt_propagation off

extern u8 gCallbackQueueThread0Stack[];
extern void OS_DestroyThread(void *thread);
extern void OS_CreateThread(void *thread, void *entryFunc, u32 arg, void *stk, u32 size, u32 prio);

void CallbackQueue_CancelHeadAndRestartWorker(CallbackQueueHandle handle)
{
    u32 handleWord = handle.encodedHandle;
    u32 bankIndex = (handleWord << 29) >> 30;
    CallbackQueueBank *bank = &gCallbackQueueFirstHeadIndex[bankIndex];
    CallbackQueueEntry *handleEntry = &bank->entries[(handleWord << 24) >> 27];
    CallbackQueueEntry *entries;
    u32 workerThreadOffset;
    s32 headIndex;
    u32 interruptState;
    if ((handleEntry->handle.encodedHandle >> 8) != (handleWord >> 8)) return;
    if (handleEntry->callback == 0) return;
    workerThreadOffset = bankIndex * 0xc0;
    OS_DestroyThread((u8 *)gCallbackQueueFirstWorkerThread + workerThreadOffset);
    interruptState = OS_DisableInterrupts();
    headIndex = bank->headIndex;
    entries = bank->entries;
    if (entries[headIndex].callback != 0) {
        entries[headIndex].callback = 0;
        bank->headIndex = (headIndex + 1) % 32;
    }
    OS_RestoreInterrupts(interruptState);
    OS_CreateThread((u8 *)gCallbackQueueFirstWorkerThread + workerThreadOffset, CallbackQueue_ThreadMain, bankIndex, gCallbackQueueThread0Stack + (bankIndex << 11) + 0x800, 0x800, bankIndex + 0x14);
}
#pragma pop

#pragma push
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off

extern u32 gSystemVBlankDeferredWorkRequested;
extern u8 gCallbackQueueFirstSequenceCounter[];
extern u8 gCallbackQueueRecordsAndSecondHeaderStorage[];
extern u32 gOsThreadInfo[];
extern u8 gCallbackQueueThread1StackPrefix[0x800];
extern void OS_InitThread(void);
extern void OS_SetThreadStackWarningOffset(void *thread, u32 warningOffset);

void CallbackQueue_Initialize(u32 stackWarningOffset)
{
    s32 recordIndex;
    s32 bankIndex;
    gCallbackQueueVBlankCount = 0;
    gSystemVBlankDeferredWorkRequested = 0;
    bankIndex = 0;
    goto ocond;
obody:
    *(volatile u32 *)((u8 *)gCallbackQueueFirstHeadIndex + bankIndex * 0x208) = 0;
    *(volatile u32 *)(gCallbackQueueFirstSequenceCounter + bankIndex * 0x208) = 0;
    recordIndex = 0;
    goto icond;
ibody:
    *(u32 *)(gCallbackQueueRecordsAndSecondHeaderStorage + bankIndex * 0x208 + recordIndex * 16) = 0;
    recordIndex++;
icond:
    if (recordIndex < 0x20) goto ibody;
    bankIndex++;
ocond:
    if (bankIndex < 2) goto obody;
    OS_InitThread();
    gCallbackQueueInitializingThread = (void *)gOsThreadInfo[1];
    OS_SetThreadStackWarningOffset((void *)gOsThreadInfo[1], stackWarningOffset);
    OS_CreateThread(gCallbackQueueFirstWorkerThread, CallbackQueue_ThreadMain, 0, gCallbackQueueThread1StackPrefix, 0x800, 0x14);
    OS_CreateThread(&gCallbackQueueSecondWorkerThread, CallbackQueue_ThreadMain, 1, gCallbackQueueThread1StackPrefix + sizeof(gCallbackQueueThread1StackPrefix), 0x800, 0x16);
}
#pragma pop

extern s8 gFileEntryReadThreadStateAndPathHashSize;
extern void FileEntry_WakeReadThread(u32 a);
extern void AudioStream_WakeThread(void);

void System_WakeThreadsOnVBlank(void)
{
    u32 interruptState = OS_DisableInterrupts();
    gCallbackQueueVBlankCount++;
    if (gFileEntryReadThreadStateAndPathHashSize == 1) {
        gFileEntryReadThreadStateAndPathHashSize = 2;
        FileEntry_WakeReadThread(2);
    } else {
        OS_RestoreInterrupts(interruptState);
        AudioStream_WakeThread();
    }
}

extern void Thread_YieldToThread(void *thread);

void CallbackQueue_YieldToInitializingThread(void)
{
    Thread_YieldToThread(gCallbackQueueInitializingThread);
}

extern void FileEntry_YieldToReadThread(void);

void CallbackQueue_WaitForVBlanks(s32 requestedVBlankCount)
{
    do {
        gSystemVBlankDeferredWorkRequested = 1;
        FileEntry_YieldToReadThread();
    } while (requestedVBlankCount > gCallbackQueueVBlankCount);
    gCallbackQueueVBlankCount = 0;
}

extern void Graphics_RequestBufferSwap(void);

void Graphics_RequestSwapAndWaitForVBlankCount(s32 requestedVBlankCount)
{
    do {
        gSystemVBlankDeferredWorkRequested = 1;
        Graphics_RequestBufferSwap();
        FileEntry_YieldToReadThread();
    } while (requestedVBlankCount > gCallbackQueueVBlankCount);
    gCallbackQueueVBlankCount = 0;
}

u32 CallbackQueue_Enqueue(u32 callbackAddress, u32 bankIndex, u32 callbackArgument, u32 completionCallbackAddress)
{
    CallbackQueueEntry *entry = 0;
    CallbackQueueBank *bank;
    s32 recordIndex;
    s32 scannedEntryCount;
    u32 sequenceNumber;
    u32 interruptState = OS_DisableInterrupts();
    bank = (CallbackQueueBank *)((u8 *)gCallbackQueueFirstHeadIndex + bankIndex * 0x208);
    recordIndex = *(s32 *)((u8 *)gCallbackQueueFirstHeadIndex + bankIndex * 0x208);
    scannedEntryCount = 0;
    goto cond;
body:
    if (bank->entries[recordIndex].callback == 0) {
        entry = &bank->entries[recordIndex];
        entry->completionCallback = (CallbackQueueFunction)completionCallbackAddress;
        entry->argument = callbackArgument;
        entry->callback = (CallbackQueueFunction)callbackAddress;
        entry->handle.fields.bankIndex = bankIndex;
        entry->handle.fields.recordIndex = recordIndex;
        sequenceNumber = bank->sequenceCounter;
        bank->sequenceCounter = sequenceNumber + 1;
        entry->handle.fields.sequence = sequenceNumber;
        entry->handle.fields.valid = 1;
        goto done;
    }
    recordIndex = (recordIndex + 1) % 32;
    scannedEntryCount++;
cond:
    if (scannedEntryCount < 0x20) goto body;
done:
    OS_RestoreInterrupts(interruptState);
    return *(u32 *)((u8 *)entry + 0xc);
}

s32 CallbackQueue_CountPendingEntries(s32 bankIndex)
{
    CallbackQueueBank *bank = &gCallbackQueueFirstHeadIndex[bankIndex];
    s32 pendingEntryCount = 0;
    s32 recordIndex = 0;
    goto cond;
body:
    if (bank->entries[recordIndex].callback != 0) pendingEntryCount++;
    recordIndex++;
cond:
    if (recordIndex < 0x20) goto body;
    return pendingEntryCount;
}

BOOL CallbackQueue_IsHandlePending(CallbackQueueHandle handle)
{
    u32 handleWord = handle.encodedHandle;
    CallbackQueueBank *bank = &gCallbackQueueFirstHeadIndex[(handleWord << 29) >> 30];
    CallbackQueueEntry *entry = &bank->entries[(handleWord << 24) >> 27];
    if ((handleWord >> 8) == (entry->handle.encodedHandle >> 8)) {
        if (entry->callback != 0) return 1;
    }
    return 0;
}

CallbackQueueBank gCallbackQueueFirstHeadIndex[2] = {0};
void *gCallbackQueueInitializingThread = 0;
CallbackQueueThreadStorage gCallbackQueueFirstWorkerThread[2] = {0};
s32 gCallbackQueueVBlankCount = 0;
