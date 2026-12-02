#include "types.h"

typedef struct { u8 pad[8]; s32 state; } SetupTaskView;

extern s32 FileEntry_AreAllDone(void);
extern void FileEntry_SetReadChunkSize(s32);
extern void Graphics_ConfigureDisplayLayout(s32);
extern void SystemData_LoadInitialTables(void);
extern void EventScript_BeginArchiveIndexLoads(void);
extern void UiObj_InitRegistryAndPool(void);
extern void UiResource_LoadMenuColorAndIconTables(void);
extern void UiResource_BeginFaceArchiveIndexLoad(void);
extern void Text_InitFontResources(void);
extern void SpriteResource_LoadArchiveIndexesThunk(void);
extern void Map_LoadControlFilesBlocking(void);
extern void Msg_InitializeGroupsAndArchiveIndices(void);
extern void MenuGraphics_LoadIconAnimationIndex(void);
extern void EventScript_InitResourceState(void);
extern void EventScript_InitializeTaskIndexRecords(void);
extern void UiResourceBatch_InitPool(void);
extern void UiResource_ClearLoadRequests(void);
extern void UiTexture_InitCache(void);
extern void Setup_InitializeRuntimeDefaults(void);
extern s32 SystemData_PollLoads(void);
extern void EventScript_FinishArchiveIndexLoads(void);
extern void UiResource_FinalizeMenuColorAndIconTableLoads(void);
extern void UiResource_FinishFaceArchiveIndexLoad(void);
extern void SystemData_LoadTable(s32, s32);
extern void ResourceLoad_BeginEntryDataPairLoads(s32, s32);
extern s32 ResourceLoad_PollEntryDataPairLoads(void);
extern void EventScript_PlaceTemplateUnitsAndObjects(s32);
extern void ResourceLoad_ReleaseEntryDataPair(void);
extern void SystemData_FreeTable(s32);
extern void Setup_StartInitialEventScript(void);
extern s32 EventScript_IsQueueActive(void);
extern void Sound_UnloadCommonBanks(s32);
extern void Sound_RequestCommonBanks(s32);
extern s32 Sound_FinishCommonBankLoads(s32);
extern void Setup_FinishInitialEventSequence(void);

void Setup_SequenceStep(SetupTaskView *task) {
    switch (task->state) {
    case 0:
        break;
    case 1:
        if (FileEntry_AreAllDone() == 0) break;
        FileEntry_SetReadChunkSize(0x40000);
        Graphics_ConfigureDisplayLayout(0);
        SystemData_LoadInitialTables();
        EventScript_BeginArchiveIndexLoads();
        UiObj_InitRegistryAndPool();
        UiResource_LoadMenuColorAndIconTables();
        UiResource_BeginFaceArchiveIndexLoad();
        Text_InitFontResources();
        SpriteResource_LoadArchiveIndexesThunk();
        Map_LoadControlFilesBlocking();
        Msg_InitializeGroupsAndArchiveIndices();
        MenuGraphics_LoadIconAnimationIndex();
        EventScript_InitResourceState();
        EventScript_InitializeTaskIndexRecords();
        UiResourceBatch_InitPool();
        UiResource_ClearLoadRequests();
        UiTexture_InitCache();
        Setup_InitializeRuntimeDefaults();
        task->state = 2;
        break;
    case 2:
        if (FileEntry_AreAllDone() == 0) break;
        if (SystemData_PollLoads() == 0) break;
        EventScript_FinishArchiveIndexLoads();
        UiResource_FinalizeMenuColorAndIconTableLoads();
        UiResource_FinishFaceArchiveIndexLoad();
        SystemData_LoadTable(3, -1);
        SystemData_LoadTable(2, -1);
        task->state = 3;
        break;
    case 3:
        if (SystemData_PollLoads() == 0) break;
        ResourceLoad_BeginEntryDataPairLoads(0, 7);
        task->state = 4;
        break;
    case 4:
        if (ResourceLoad_PollEntryDataPairLoads() == 0) break;
        EventScript_PlaceTemplateUnitsAndObjects(1);
        ResourceLoad_ReleaseEntryDataPair();
        SystemData_FreeTable(2);
        SystemData_FreeTable(3);
        Setup_StartInitialEventScript();
        task->state = 5;
        break;
    case 5:
        if (EventScript_IsQueueActive() != 0) break;
        Sound_UnloadCommonBanks(2);
        Sound_RequestCommonBanks(5);
        task->state = 6;
        break;
    case 6:
        if (Sound_FinishCommonBankLoads(5) == 0) break;
        if (FileEntry_AreAllDone() == 0) break;
        FileEntry_SetReadChunkSize(0x800);
        Setup_FinishInitialEventSequence();
        task->state = 8;
        break;
    }
}
