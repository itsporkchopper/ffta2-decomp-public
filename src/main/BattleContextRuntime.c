#include "battle_context.h"
#include "script_vm.h"

typedef struct {
    u8 pad[0x14];
    void *data;
    s32 fileSize;
    u8 pad1c[8];
    BattleContext *battleContext;
} FileLoadRequestView;


extern BattleControl gBattleControl;
extern u32 gBattleWorkerPauseTask;
extern u8 gBattleLoadedScriptEntryArgumentFormat[];
extern u8 gBattleAtProcessPath[], gBattleNaUnitAnimTablePath[], gBattleNaSplashPath[], gBattleNaShadowPath[], gBattleNaXLShadowPath[];
extern u8 gBattleReplacementScriptEntryArgumentFormat[];

extern BattleContext *Battle_GetContext(void);
extern s32 Battle_GetMaxScriptProgramFileSize(s32 task);
extern void *Mem_AllocHeap6(u32 sizeBytes);
extern void MI_CpuCopy8(void *sourceAddress, void *destination, s32 byteCount);
extern void Mem_Free(void *ptr);
extern void MI_CpuFill8(void *destination, s32 fillValue, s32 byteCount);
extern ScriptVmNativeFunction BattleScript_DispatchBuiltinOrNative;
extern void SpriteResource_DecodeAnimationTable(void *cache, void *encodedTable);
extern void SpriteFrame_AllocateTextureAndPalette(void *resource, s32 *textureAddressOut, s32 *paletteAddressOut);
extern void SpriteFrame_UploadGraphicsAndWait(void *resource, s32 textureAddress, s32 paletteAddress, s32 task);
extern void UnitActorManager_CreateSplashFrame(void *unitActorManager, void *resource, s32 textureAddress, s32 paletteAddress);
extern void SpriteFrame_AllocTextureForResource(void *resource, s32 *textureAddressOut);
extern void SpriteFrame_UploadTextureAndWait(void *resource, s32 textureAddress, void *task);
extern void UnitActorManager_CreateShadowFrame(void *actorManager, void *resource, s32 textureAddress, s32 paletteAddress);
extern void SpriteFrame_AllocateTextureStorage(void *resource, s32 *textureAddressOut);
extern void SpriteFrame_QueueTextureUploadAndWait(void *resource, s32 textureAddress, void *task);
extern void UnitActorManager_CreateXLShadowFrame(void *actorManager, void *resource, s32 textureAddress, s32 paletteAddress);
extern void FileLoadQueue_Init(void *queue, void *requests, s32 requestCount);
extern void Battle_ResetUnitWindowState(void);
extern void MapCursor_UpdatePositionSnapshot(void);
extern void FileLoadQueue_Enqueue(void *queue, void *path, void *onLoaded, void *userData, s32 priority, s32 stackSize);
extern void SpriteResource_InitCache(void *cache, void *allocPrimaryBuffer, void *allocFallbackBuffer, void *allocReadBuffer);
extern void SpriteAnim_InitManager(void *manager, void *cache);
extern void UnitActorManager_Init(void *actorManager, void *spriteAnimManager);
extern void BattleMapObject_ClearManagerState(void *mapObjectContext, void *b);
extern void EfxAux_SetPlaybackBuffersSuspended(s32 flag);
extern void FileLoadQueue_Wait(void *queue, void *task);
extern void Mem_TryAllocHeap6(void), Mem_AllocHeap5(void), Mem_AllocHeap5Tail(void);
extern u32 Task_Create(s32 heapId, void *entryPoint, s32 stackByteCount, s32 taskId);
extern void Battle_LoadActorAuxiliaryGraphicsTask(BattleTask *task);
extern void UnitActorManager_LoadSplashGraphics(void *actorManager, void *task, s32 frameAlreadyCreated);
extern void UnitActorManager_LoadShadowTexture(void *actorManager, void *task, s32 paletteAddress, s32 frameAlreadyCreated);
extern void UnitActorManager_LoadXLShadowTexture(void *actorManager, void *task, s32 paletteAddress, s32 frameAlreadyCreated);
extern void SpriteAnim_RequestAllGraphicsUploads(void *manager);
extern void Battle_ReleaseUnitAiRuntime(void);
extern void SpriteFrame_FreeRuntimeAndClear(s32 **frameRuntimeStorage);
extern void Battle_ReleaseActionList(u32 actionList);
extern void UnitActorManager_ReleaseActorsAndFrames(void *manager);
extern void SpriteAnim_FreeManager(void *manager);
extern void SpriteResource_FreeCache(void *cache);
extern void Battle_ClearTileSearchQueueAndReleaseBuffer(void);
extern void BattleCalc_Release(void *calcRuntime);
extern void Battle_ClearMapObjects(void);
extern void BattleVisual_ReleaseDisplayRuntime(void);
extern void Battle_ClearArrowFrameAndInstances(void);
extern BOOL Battle_IsRuntimeIdleOrSpriteRequestsPending(void);
extern s32 UnitActor_AreAllQueuesEmpty(void *actorManager);
extern void Task_PauseById(s32 a);
extern void Battle_ResetUnitAiRuntimeState(void);
extern void Battle_InitializeTileSearchQueueAndBuffer(void);
extern void Battle_SetUnitSelectionEnabled(s32 enabled);
extern s32 FileEntry_HasFreeSlot(void);
extern s32 FileEntry_Open(void *pathAddress);
extern s32 FileEntry_GetSize(s32 entry);
extern void FileEntry_StartRead(s32 entry, void *destinationAddress, s32 byteCount);
extern s32 FileEntry_IsDone(s32 entry);
extern void FileEntry_Close(s32 slot);

void Battle_OnAtProcessLoaded(FileLoadRequestView *request, s32 task)
{
    BattleContext *battleContext = request->battleContext;
    void *programData;
    s32 vmSizeBytes;
    programData = Mem_AllocHeap6(Battle_GetMaxScriptProgramFileSize(task));
    MI_CpuCopy8(request->data, programData, request->fileSize);
    Mem_Free(request->data);
    request->data = 0;
    vmSizeBytes = ScriptVm_CalcContextSize(0x10, 0x400);
    battleContext->battleScriptVm = Mem_AllocHeap6(vmSizeBytes);
    MI_CpuFill8(battleContext->battleScriptVm, 0, vmSizeBytes);
    ScriptVm_BindProgram(battleContext->battleScriptVm, programData, 0x400, BattleScript_DispatchBuiltinOrNative);
    ScriptVm_PrepareEntryCall(battleContext->battleScriptVm, gBattleLoadedScriptEntryArgumentFormat, 0);
}

void Battle_OnAnimationTableLoaded(FileLoadRequestView *request)
{
    SpriteResource_DecodeAnimationTable(&request->battleContext->spriteResourceCache, request->data);
    Mem_Free(request->data);
    request->data = 0;
}

void Battle_OnSplashLoaded(FileLoadRequestView *request, s32 task)
{
    BattleContext *battleContext;
    void *spriteResource;
    s32 textureAddress, paletteAddress;
    spriteResource = request->data;
    battleContext = request->battleContext;
    SpriteFrame_AllocateTextureAndPalette(spriteResource, &textureAddress, &paletteAddress);
    SpriteFrame_UploadGraphicsAndWait(spriteResource, textureAddress, paletteAddress, task);
    UnitActorManager_CreateSplashFrame(&battleContext->actorManager, spriteResource, textureAddress, paletteAddress);
    Mem_Free(request->data);
    request->data = 0;
}

void Battle_OnShadowLoaded(FileLoadRequestView *request, BattleTask *task)
{
    BattleContext *battleContext;
    void *spriteResource;
    s32 textureAddress;
    s32 *w;
    spriteResource = request->data;
    battleContext = request->battleContext;
    SpriteFrame_AllocTextureForResource(spriteResource, &textureAddress);
    SpriteFrame_UploadTextureAndWait(spriteResource, textureAddress, task);
    for (;;) {
        w = battleContext->actorManager.frameSequenceState.frameRuntime;
        if (w != 0) break;
        task->yield(1);
    }
    UnitActorManager_CreateShadowFrame(&battleContext->actorManager, spriteResource, textureAddress, w[2]);
    Mem_Free(request->data);
    request->data = 0;
}

void Battle_OnXLShadowLoaded(FileLoadRequestView *request, BattleTask *task)
{
    BattleContext *battleContext;
    void *spriteResource;
    s32 textureAddress;
    s32 *w;
    spriteResource = request->data;
    battleContext = request->battleContext;
    SpriteFrame_AllocateTextureStorage(spriteResource, &textureAddress);
    SpriteFrame_QueueTextureUploadAndWait(spriteResource, textureAddress, task);
    for (;;) {
        w = battleContext->actorManager.frameSequenceState.frameRuntime;
        if (w != 0) break;
        task->yield(1);
    }
    UnitActorManager_CreateXLShadowFrame(&battleContext->actorManager, spriteResource, textureAddress, w[2]);
    Mem_Free(request->data);
    request->data = 0;
}

void Battle_CreateContext(BattleTask *task)
{
    struct { u8 queue[12]; u8 requests[0x140]; } loadQueueStorage;
    BattleContext *battleContext;
    u8 controlFlags;
    gBattleControl.battleContext = 0;
    MI_CpuFill8(loadQueueStorage.requests, 0, 0x140);
    FileLoadQueue_Init(loadQueueStorage.queue, loadQueueStorage.requests, 8);
    gBattleControl.actorPaletteEffectWaitCount = 0;
    Battle_ResetUnitWindowState();
    MapCursor_UpdatePositionSnapshot();
    MapCursor_UpdatePositionSnapshot();
    battleContext = Mem_AllocHeap6(sizeof(BattleContext));
    MI_CpuFill8(battleContext, 0, sizeof(BattleContext));
    battleContext->random.state = *(u32 *)0x027ffc3c;
    battleContext->random.multiplier = 0x5d588b65;
    battleContext->random.increment = 0x269ec3;
    FileLoadQueue_Enqueue(loadQueueStorage.queue, gBattleAtProcessPath, Battle_OnAtProcessLoaded, battleContext, 0xa9, 0x1000);
    FileLoadQueue_Enqueue(loadQueueStorage.queue, gBattleNaUnitAnimTablePath, Battle_OnAnimationTableLoaded, battleContext, 0xa9, 0x1000);
    FileLoadQueue_Enqueue(loadQueueStorage.queue, gBattleNaSplashPath, Battle_OnSplashLoaded, battleContext, 0xa9, 0x1000);
    FileLoadQueue_Enqueue(loadQueueStorage.queue, gBattleNaShadowPath, Battle_OnShadowLoaded, battleContext, 0xa9, 0x1000);
    SpriteResource_InitCache(&battleContext->spriteResourceCache, Mem_TryAllocHeap6, Mem_AllocHeap5, Mem_AllocHeap5Tail);
    SpriteAnim_InitManager(&battleContext->spriteAnimManager, &battleContext->spriteResourceCache);
    UnitActorManager_Init(&battleContext->actorManager, &battleContext->spriteAnimManager);
    for (;;) {
        controlFlags = gBattleControl.flags;
        if (controlFlags & 1) break;
        task->yield(1);
    }
    if (controlFlags & 2) {
        FileLoadQueue_Enqueue(loadQueueStorage.queue, gBattleNaXLShadowPath, Battle_OnXLShadowLoaded, battleContext, 0xa9, 0x1000);
    }
    BattleMapObject_ClearManagerState(battleContext->mapObjectManager, task);
    EfxAux_SetPlaybackBuffersSuspended(0);
    FileLoadQueue_Wait(loadQueueStorage.queue, task);
    battleContext->task = task;
    gBattleControl.battleContext = battleContext;
}

u32 Battle_AreActorAuxiliaryGraphicsLoaded(void)
{
    return gBattleControl.auxiliaryGraphicsLoaded;
}

void Battle_StartActorAuxiliaryGraphicsLoad(void)
{
    gBattleControl.auxiliaryGraphicsLoaded = 0;
    Task_Create(5, Battle_LoadActorAuxiliaryGraphicsTask, 0x2000, 0xa9);
}

void Battle_LoadActorAuxiliaryGraphicsTask(BattleTask *task)
{
    UnitActorManager_LoadSplashGraphics(&Battle_GetContext()->actorManager, task, 1);
    UnitActorManager_LoadShadowTexture(&Battle_GetContext()->actorManager, task, ((s32 *)Battle_GetContext()->actorManager.frameSequenceState.frameRuntime)[2], 1);
    if (gBattleControl.flags & 2) {
        UnitActorManager_LoadXLShadowTexture(&Battle_GetContext()->actorManager, task, ((s32 *)Battle_GetContext()->actorManager.frameSequenceState.frameRuntime)[2], 1);
    }
    SpriteAnim_RequestAllGraphicsUploads(&Battle_GetContext()->spriteAnimManager);
    task->yield(4);
    gBattleControl.auxiliaryGraphicsLoaded = 1;
}

void Battle_DestroyContext(void)
{
    s32 **directionCursor;
    Battle_ReleaseUnitAiRuntime();
    if (gBattleControl.battleContext != 0) {
        if (gBattleControl.battleContext->entrySlotWorkBuffer != 0) {
            Mem_Free(Battle_GetContext()->entrySlotWorkBuffer);
            Battle_GetContext()->entrySlotWorkBuffer = 0;
        }
        directionCursor = gBattleControl.battleContext->directionCursor;
        if (directionCursor != 0) {
            SpriteFrame_FreeRuntimeAndClear(directionCursor);
            gBattleControl.battleContext->directionCursor = 0;
        }
        Battle_ReleaseActionList(gBattleControl.battleContext->currentActionList);
        gBattleControl.battleContext->currentActionList = 0;
        if (gBattleControl.battleContext->battleScriptVm != 0) {
            Mem_Free(ScriptVm_Destroy(gBattleControl.battleContext->battleScriptVm));
        }
        UnitActorManager_ReleaseActorsAndFrames(&gBattleControl.battleContext->actorManager);
        SpriteAnim_FreeManager(&gBattleControl.battleContext->spriteAnimManager);
        SpriteResource_FreeCache(&gBattleControl.battleContext->spriteResourceCache);
        Battle_ClearTileSearchQueueAndReleaseBuffer();
        BattleCalc_Release(&gBattleControl.battleContext->calcRuntime);
        Battle_ClearMapObjects();
        BattleVisual_ReleaseDisplayRuntime();
        Battle_ClearArrowFrameAndInstances();
        Mem_Free(gBattleControl.battleContext);
    }
    gBattleControl.battleContext = 0;
    gBattleControl.flags = 0;
}

void Battle_PauseWorkerTasksTask(BattleTask *task)
{
    s32 r;
    for (;;) {
        task->yield(1);
        if (Battle_IsRuntimeIdleOrSpriteRequestsPending() == 0) continue;
        if (Battle_GetContext()->spriteResourceCache.pendingLoads != 0) continue;
        if (Battle_GetContext()->spriteResourceCache.pendingLoads != 0) continue;
        if (Battle_GetContext() == 0) r = 1;
        else r = UnitActor_AreAllQueuesEmpty(&Battle_GetContext()->actorManager);
        if (r != 0) break;
    }
    Task_PauseById(0xa8);
    Task_PauseById(0xa9);
    Task_PauseById(0xaa);
    Task_PauseById(0xab);
    gBattleWorkerPauseTask = 0;
}

void Battle_StartWorkerPauseTask(void)
{
    gBattleWorkerPauseTask = Task_Create(5, Battle_PauseWorkerTasksTask, 0x1000, 0xa3);
}

BOOL Battle_IsWorkerPauseTaskAbsent(void)
{
    return gBattleWorkerPauseTask == 0;
}

#define HH (Battle_GetContext()->battleScriptVm)
void Battle_RunScriptTask(BattleTask *task)
{
    u8 scriptContext[0x218];
    s32 runResult;
    BattleContext *battleContext;
    s32 fileEntry;
    void *programBuffer;
    Battle_ResetUnitAiRuntimeState();
    Battle_InitializeTileSearchQueueAndBuffer();
    Battle_CreateContext(task);
    MI_CpuFill8(scriptContext, 0, 0x218);
    for (;;) {
        if (Battle_GetContext() == 0) break;
        HH->clientContext = scriptContext;
        *(BattleTask **)scriptContext = task;
        runResult = ScriptVm_ResumeAfterDelay(HH);
        if (runResult == 0) break;
        if (runResult == 3) {
            battleContext = Battle_GetContext();
            battleContext->runtimeActivityCount = battleContext->runtimeActivityCount + 1;
            Battle_SetUnitSelectionEnabled(0);
            for (;;) { if (FileEntry_HasFreeSlot() > 0) break; task->yield(1); }
            programBuffer = HH->program;
            fileEntry = FileEntry_Open(HH->replacementProgramPath);
            FileEntry_StartRead(fileEntry, programBuffer, FileEntry_GetSize(fileEntry));
            for (;;) { if (FileEntry_IsDone(fileEntry) != 0) break; task->yield(1); }
            FileEntry_Close(fileEntry);
            MI_CpuFill8(HH, 0, 0x2dc);
            ScriptVm_BindProgram(HH, programBuffer, 0x400, BattleScript_DispatchBuiltinOrNative);
            ScriptVm_PrepareEntryCall(HH, gBattleReplacementScriptEntryArgumentFormat, 0);
            battleContext = Battle_GetContext();
            battleContext->runtimeActivityCount = battleContext->runtimeActivityCount - 1;
        }
        task->yield(1);
    }
    Battle_DestroyContext();
}
#undef HH
