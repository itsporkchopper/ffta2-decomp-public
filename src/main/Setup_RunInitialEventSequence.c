#include "types.h"

typedef struct { u8 pad[0xc]; void (*yieldCallback)(s32); } SetupTaskView;
extern void SaveData_ResetBlocksAndInitializeCounters(void);
extern void Setup_InitializeRuntimeDefaults(void);
extern void SaveData_SetByteVariable(s32, s32);
extern void ResourceLoad_BeginEntryDataPairLoads(s32, s32);
extern s32 ResourceLoad_PollEntryDataPairLoads(void);
extern void SystemData_LoadTable(s32, s32);
extern s32 SystemData_PollLoads(void);
extern void EventScript_PlaceTemplateUnitsAndObjects(s32);
extern void ResourceLoad_ReleaseEntryDataPair(void);
extern void SystemData_FreeTable(s32);
extern void Setup_StartInitialEventScript(void);
extern s32 EventScript_IsQueueActive(void);
extern void Setup_FinishInitialEventSequence(void);

s32 Setup_RunInitialEventSequence(SetupTaskView *task, s32 b)
{
    SaveData_ResetBlocksAndInitializeCounters();
    Setup_InitializeRuntimeDefaults();
    SaveData_SetByteVariable(4, (u8)b);
    ResourceLoad_BeginEntryDataPairLoads(0, 7);
    goto c1;
b1:
    task->yieldCallback(1);
c1:
    if (ResourceLoad_PollEntryDataPairLoads() == 0) goto b1;
    SystemData_LoadTable(3, -1);
    SystemData_LoadTable(2, -1);
    goto c2;
b2:
    task->yieldCallback(1);
c2:
    if (SystemData_PollLoads() == 0) goto b2;
    EventScript_PlaceTemplateUnitsAndObjects(1);
    ResourceLoad_ReleaseEntryDataPair();
    SystemData_FreeTable(2);
    SystemData_FreeTable(3);
    Setup_StartInitialEventScript();
    goto c3;
b3:
    task->yieldCallback(1);
c3:
    if (EventScript_IsQueueActive() != 0) goto b3;
    Setup_FinishInitialEventSequence();
    return 7;
}
