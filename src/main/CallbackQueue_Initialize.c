#include "types.h"
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off

extern s32 gCallbackQueueVBlankCount;
extern u32 gSystemVBlankDeferredWorkRequested;
extern u8 gCallbackQueueFirstHeadIndex[];
extern u8 gCallbackQueueFirstSequenceCounter[];
extern u8 gCallbackQueueRecordsAndSecondHeaderStorage[];
extern u32 gOsThreadInfo[];
extern u32 gCallbackQueueInitializingThread;
extern u8 gCallbackQueueFirstWorkerThread[];
extern u8 gCallbackQueueSecondWorkerThread[];
extern u8 gCallbackQueueThread1StackPrefix[];
extern u8 gGraphicsForcedPolygonFogOverride[];
extern void OS_InitThread(void);
extern void OS_SetThreadStackWarningOffset(u32 a, u32 b);
extern void CallbackQueue_ThreadMain(s32 i);
extern void OS_CreateThread(void *t, void *fn, u32 arg, void *stk, u32 size, u32 prio);

void CallbackQueue_Initialize(u32 a)
{
    s32 j;
    s32 i;
    gCallbackQueueVBlankCount = 0;
    gSystemVBlankDeferredWorkRequested = 0;
    i = 0;
    goto ocond;
obody:
    *(volatile u32 *)(gCallbackQueueFirstHeadIndex + i * 0x208) = 0;
    *(volatile u32 *)(gCallbackQueueFirstSequenceCounter + i * 0x208) = 0;
    j = 0;
    goto icond;
ibody:
    *(u32 *)(gCallbackQueueRecordsAndSecondHeaderStorage + i * 0x208 + j * 16) = 0;
    j++;
icond:
    if (j < 0x20) goto ibody;
    i++;
ocond:
    if (i < 2) goto obody;
    OS_InitThread();
    gCallbackQueueInitializingThread = gOsThreadInfo[1];
    OS_SetThreadStackWarningOffset(gOsThreadInfo[1], a);
    OS_CreateThread(gCallbackQueueFirstWorkerThread, CallbackQueue_ThreadMain, 0, gCallbackQueueThread1StackPrefix, 0x800, 0x14);
    OS_CreateThread(gCallbackQueueSecondWorkerThread, CallbackQueue_ThreadMain, 1, gGraphicsForcedPolygonFogOverride, 0x800, 0x16);
}
