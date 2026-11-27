#include "types.h"

typedef struct WorldMapMiniTaskContext {
    u8 pad[0xc];
    void (*yieldCallback)(s32);
} WorldMapMiniTaskContext;

typedef struct WorldMapMiniFileEntryView {
    u8 pad[0x10];
    s32 dataAddress;
} WorldMapMiniFileEntryView;

typedef struct WorldMapMiniInitStateView {
    s32 uiUpdateTaskId, uiDrawTaskId, deferredSourceFreeTaskId, projectionTaskId, efxUpdateTaskId, submitFrameCommandsTaskId, systemLayoutId, mapLayoutId;
    s32 baseWindowId, areaMapWindowId, foundation4bitTextureId;
    u8 *cursorEffect;
    s32 notRuleFileDataAddress, notRuleFileBytes, notRuleSelectedFileDataAddress, notRuleSelectedFileBytes, ruleFileDataAddress, ruleFileBytes, ruleSelectedFileDataAddress, ruleSelectedFileBytes;
    u8 notRuleResourceSlot, notRuleSelectedResourceSlot, ruleResourceSlot, ruleSelectedResourceSlot;
    u8 pad54[0xfc - 0x54];
    s16 hoverTextId;
    u8 pad_fe[2];
    s32 areaGroupIndex;
    u8 pad104[0x108 - 0x104];
    s32 miniWorldDataAddress;
    u16 previousSceneId;
    u16 previousSceneSubmode;
    s32 areaInfoWindowId;
    s32 firstGroupRecordAddress;
    u8 effectSlotStorage[0x248 - 0x118];
    s32 f248, hoverAreaId, cachedHoverAreaId, cachedInfoAreaId, lastInputAreaId, hoverSoundPrimed, f260;
    u8 pad264[0x484 - 0x264];
    u8 *subBgCharacterData;
    u8 pad488[0x530 - 0x488];
    u8 subObjSpriteResource[0x28];
    s32 subObjPaletteResource[9];
    u8 pad57c[0x5c0 - 0x57c];
    u8 *characterRegionBackup, *characterPrefixBackup, *nextCharacterPrefixBackup;
} WorldMapMiniInitStateView;

typedef struct Z { u8 pad[0xc]; u16 a; u16 b; } Z;
extern WorldMapMiniInitStateView *gWorldMapMiniRuntimeState;
extern u16 gWorldMapMiniReturnSceneSubmode;
extern s8 gAuctionSelectedAreaId;
extern s32 gUiWindowSharedHelpLayoutResource;
extern u8 gWorldMapMiniMiniWorldBackTextureName[], gWorldMapMiniMiniWorldGraTextureName[], gWorldMapMiniComFigureTextureName[];
extern u8 gWorldMapMiniAucFoundation4bitTextureName[], gWorldMapMiniAucFoundationTextureName[], gWorldMapMiniComSignalTextureName[];
extern u8 gWorldMapMiniAucSysLayoutName[], gWorldMapMiniMiniMapLayoutName[], gWorldMapMiniHelpLayoutName[];
extern u8 gWorldMapMiniWorldMiniPath[], gWorldMapMiniSsNotRulePalettePath[], gWorldMapMiniSsNotRuleSelPalettePath[];
extern u8 gWorldMapMiniSsRulePalettePath[], gWorldMapMiniSsRuleSelPalettePath[];

extern s32 FileEntry_AreAllDone(void);
extern void FileEntry_SetReadChunkSize(s32);
extern void *Mem_AllocFromHeap(s32, s32, s32, s32);
extern void MI_CpuFill8(void *, s32, s32);
extern u16 *Scene_GetPreviousState(void);
extern void Graphics_ConfigureDisplayLayout(s32);
extern void Bg_ConfigureSubLayout(s32);
extern void GraphicsHeap_Init(s32);
extern void Scene_InitializeUiResources(s32);
extern void Efx_InitializeSceneRuntime(void);
extern s32 Task_Create(s32, void *, s32, s32);
extern void Scene_UpdateUiTask(void);
extern void Scene_DrawUiTask(void);
extern void GraphicsTransferQueue_FreeDeferredSourcesTask(void);
extern void Scene3D_SetupProjection(void);
extern void Efx_UpdateFrameTask(void);
extern void Graphics_SubmitFrameCommandsTask(void);
extern void WorldMapMini_BeginSubBgGraphicsLoad(s32);
extern void MenuGraphics_BeginResourceLoad(void *, s32, s32);
extern s32 MenuGraphics_FinishSpriteLoad(void *);
extern s32 MenuGraphics_FinishResourceLoad(void *);
extern void MenuGraphics_QueueSubObjTextures(void *);
extern void MenuGraphics_QueueSubObjPalette(void *);
extern s32 MenuGraphics_PollSpriteTextureTransfer(void *);
extern s32 MenuGraphics_PollPaletteTransfer(void *);
extern void WorldMapMini_WaitForSubBgGraphicsLoad(WorldMapMiniTaskContext *);
extern void Auction_RequestSharedDataTables(void);
extern s32 UiTexture_GetOrLoad(s32, void *, s32, s32);
extern s32 UiLayout_Load(void *, s32);
extern s32 UiResource_AreLoadsComplete(void);
extern WorldMapMiniFileEntryView *FileEntry_OpenAndRead(void *, s32);
extern s32 FileEntry_GetSize(WorldMapMiniFileEntryView *);
extern s32 SystemData_PollLoads(void);
extern void FileEntry_Close(WorldMapMiniFileEntryView *);
extern s32 Auction_GetGroupRecord(s32);
extern s32 UiTexture_AddPaletteFromMemory(s32, s32, s32);
extern s32 UiTexture_PollTransfers(s32, s32);
extern void Mem_Free(s32);
extern s32 SaveData_GetByteVariable(s32);
extern u8 *Auction_GetSavedState(void);
extern void memcpy(void *, void *, s32);
extern s32 Auction_GetAssignmentGroupIndex(s32);
extern s32 UiObj_Create(s32, s32, void *, s32);
extern void WorldMapMini_HandleBaseWindowMessage(void);
extern void WorldMapMini_HandleAreaMapMessage(void);
extern void WorldMapMini_HandleAreaInfoWindowMessage(void);
extern void WorldMapMini_LoadDetailItemIconTiles(WorldMapMiniTaskContext *);
extern void WorldMapMini_RebuildDetailContent(s32);
extern void WorldMapMini_QueueSubBgGraphicsAndWait(WorldMapMiniTaskContext *);
extern s32 WorldMapMini_CreateSpriteEntry(s32, s32, s32, s32, s32);
extern void Task_SetPostCallback(WorldMapMiniTaskContext *, void *);
extern void WorldMapMini_UpdateEffectTransformsAndSprites(void);
extern void UiTextPanel_AcquireGroup(void);
extern void UiTextPanel_SetGroupOffset(s32, s32, s32);
extern void UiTextPanel_Show(s32, s32, s32, s32);
extern void WorldMapMini_UpdateAreaText(s32);
extern u8 *WorldMapMini_AllocateEffectSlot(void);
extern s32 EfxCommon_CreateInstanceHandleThunk(s32, void *, void *);
extern void EfxCommon_StartCachedInstanceSequenceFromByteId(s32, s32);
extern void Auction_RunScreenFade(WorldMapMiniTaskContext *, s32);

void WorldMapMini_Initialize(WorldMapMiniTaskContext *task)
{
    s32 one;
    s32 miniWorldGraTextureId;
    s32 selectedAreaId;
    WorldMapMiniFileEntryView *miniWorldFileEntry, *notRuleFileEntry, *notRuleSelectedFileEntry, *ruleFileEntry, *ruleSelectedFileEntry;
    u8 *worldData;
    s32 x, cursorCenterY;
    u8 *areaRectStateBase;
    u8 *cursorEffect;

w0:
    if (FileEntry_AreAllDone() == 0) { task->yieldCallback(1); goto w0; }
    FileEntry_SetReadChunkSize(0x40000);
    gWorldMapMiniRuntimeState = Mem_AllocFromHeap(6, 0x5d8, 3, 1);
    MI_CpuFill8(gWorldMapMiniRuntimeState, 0, 0x5d8);
    gWorldMapMiniRuntimeState->f248 = -1;
    gWorldMapMiniRuntimeState->hoverTextId = -1;
    {
        u16 *stateWords = Scene_GetPreviousState();
        u16 previousSceneId = stateWords[0];
        u16 previousSceneSubmode = stateWords[1];
        u32 returnSubmodeCandidate;
        stateWords = (u16 *)((u8 *)gWorldMapMiniRuntimeState + 0x100);
        stateWords[6] = previousSceneId;
        stateWords[7] = previousSceneSubmode;
        returnSubmodeCandidate = ((u16 *)((u8 *)gWorldMapMiniRuntimeState + 0x100))[7];
        gWorldMapMiniReturnSceneSubmode = returnSubmodeCandidate;
        if (returnSubmodeCandidate != 2 && returnSubmodeCandidate != 6) gWorldMapMiniReturnSceneSubmode = 6;
    }
    Graphics_ConfigureDisplayLayout(8);
    if (gWorldMapMiniReturnSceneSubmode == 2) Bg_ConfigureSubLayout(3);
    GraphicsHeap_Init(6);
    Scene_InitializeUiResources(6);
    Efx_InitializeSceneRuntime();
    gWorldMapMiniRuntimeState->uiUpdateTaskId = Task_Create(6, Scene_UpdateUiTask, 0, 0xa9);
    gWorldMapMiniRuntimeState->uiDrawTaskId = Task_Create(6, Scene_DrawUiTask, 0, 0xad);
    gWorldMapMiniRuntimeState->deferredSourceFreeTaskId = Task_Create(6, GraphicsTransferQueue_FreeDeferredSourcesTask, 0, 0xb0);
    gWorldMapMiniRuntimeState->projectionTaskId = Task_Create(6, Scene3D_SetupProjection, 0, 0xab);
    gWorldMapMiniRuntimeState->efxUpdateTaskId = Task_Create(6, Efx_UpdateFrameTask, 0, 0xa8);
    gWorldMapMiniRuntimeState->submitFrameCommandsTaskId = Task_Create(6, Graphics_SubmitFrameCommandsTask, 0, 0xac);
    switch (gWorldMapMiniReturnSceneSubmode) {
    case 2:
        WorldMapMini_BeginSubBgGraphicsLoad(6);
        {
            WorldMapMiniInitStateView *state = gWorldMapMiniRuntimeState;
            MI_CpuFill8(state->subObjSpriteResource, 0, 0x28);
            *(s32 *)(state->subObjSpriteResource + 0x1c) = -1;
            *(s32 *)(state->subObjSpriteResource + 0x20) = 5;
            MenuGraphics_BeginResourceLoad(gWorldMapMiniRuntimeState->subObjSpriteResource, 0x52, 2);
        }
        {
            u8 *biasedSubObjPaletteBase = (u8 *)gWorldMapMiniRuntimeState + 0x158;
            MI_CpuFill8(biasedSubObjPaletteBase + 0x400, 0, 0x24);
            *(s32 *)(biasedSubObjPaletteBase + 0x418) = -1;
            *(s32 *)(biasedSubObjPaletteBase + 0x41c) = 5;
            MenuGraphics_BeginResourceLoad((u8 *)gWorldMapMiniRuntimeState + 0x558, 0x51, 2);
        }
    w1:
        if (MenuGraphics_FinishSpriteLoad(gWorldMapMiniRuntimeState->subObjSpriteResource) == 0
            || MenuGraphics_FinishResourceLoad((u8 *)gWorldMapMiniRuntimeState + 0x558) == 0) {
            task->yieldCallback(1);
            goto w1;
        }
        MenuGraphics_QueueSubObjTextures(gWorldMapMiniRuntimeState->subObjSpriteResource);
        MenuGraphics_QueueSubObjPalette((u8 *)gWorldMapMiniRuntimeState + 0x558);
    w2:
        if (MenuGraphics_PollSpriteTextureTransfer(gWorldMapMiniRuntimeState->subObjSpriteResource) == 0
            || MenuGraphics_PollPaletteTransfer((u8 *)gWorldMapMiniRuntimeState + 0x558) == 0) {
            task->yieldCallback(1);
            goto w2;
        }
        WorldMapMini_WaitForSubBgGraphicsLoad(task);
        break;
    case 6:
        break;
    }
    Auction_RequestSharedDataTables();
    UiTexture_GetOrLoad(0, gWorldMapMiniMiniWorldBackTextureName, 1, 0);
    miniWorldGraTextureId = UiTexture_GetOrLoad(0, gWorldMapMiniMiniWorldGraTextureName, 1, 0);
    UiTexture_GetOrLoad(0, gWorldMapMiniComFigureTextureName, 1, 0);
    gWorldMapMiniRuntimeState->foundation4bitTextureId = UiTexture_GetOrLoad(0, gWorldMapMiniAucFoundation4bitTextureName, 3, 0);
    UiTexture_GetOrLoad(0, gWorldMapMiniAucFoundationTextureName, 3, 0);
    UiTexture_GetOrLoad(0, gWorldMapMiniComSignalTextureName, 2, 0);
    gWorldMapMiniRuntimeState->systemLayoutId = UiLayout_Load(gWorldMapMiniAucSysLayoutName, 1);
    gWorldMapMiniRuntimeState->mapLayoutId = UiLayout_Load(gWorldMapMiniMiniMapLayoutName, 1);
    gUiWindowSharedHelpLayoutResource = UiLayout_Load(gWorldMapMiniHelpLayoutName, 2);
w3:
    if (UiResource_AreLoadsComplete() == 0) { task->yieldCallback(1); goto w3; }
    miniWorldFileEntry = FileEntry_OpenAndRead(gWorldMapMiniWorldMiniPath, 6);
    gWorldMapMiniRuntimeState->miniWorldDataAddress = miniWorldFileEntry->dataAddress;
    notRuleFileEntry = FileEntry_OpenAndRead(gWorldMapMiniSsNotRulePalettePath, 6);
    notRuleSelectedFileEntry = FileEntry_OpenAndRead(gWorldMapMiniSsNotRuleSelPalettePath, 6);
    ruleFileEntry = FileEntry_OpenAndRead(gWorldMapMiniSsRulePalettePath, 6);
    ruleSelectedFileEntry = FileEntry_OpenAndRead(gWorldMapMiniSsRuleSelPalettePath, 6);
    gWorldMapMiniRuntimeState->notRuleFileDataAddress = notRuleFileEntry->dataAddress;
    gWorldMapMiniRuntimeState->notRuleFileBytes = FileEntry_GetSize(notRuleFileEntry);
    gWorldMapMiniRuntimeState->notRuleSelectedFileDataAddress = notRuleSelectedFileEntry->dataAddress;
    gWorldMapMiniRuntimeState->notRuleSelectedFileBytes = FileEntry_GetSize(notRuleSelectedFileEntry);
    gWorldMapMiniRuntimeState->ruleFileDataAddress = ruleFileEntry->dataAddress;
    gWorldMapMiniRuntimeState->ruleFileBytes = FileEntry_GetSize(ruleFileEntry);
    gWorldMapMiniRuntimeState->ruleSelectedFileDataAddress = ruleSelectedFileEntry->dataAddress;
    gWorldMapMiniRuntimeState->ruleSelectedFileBytes = FileEntry_GetSize(ruleSelectedFileEntry);
w4:
    if (FileEntry_AreAllDone() == 0 || SystemData_PollLoads() == 0) { task->yieldCallback(1); goto w4; }
    FileEntry_Close(miniWorldFileEntry);
    FileEntry_Close(notRuleFileEntry);
    FileEntry_Close(notRuleSelectedFileEntry);
    FileEntry_Close(ruleFileEntry);
    FileEntry_Close(ruleSelectedFileEntry);
    gWorldMapMiniRuntimeState->firstGroupRecordAddress = Auction_GetGroupRecord(0);
    gWorldMapMiniRuntimeState->notRuleResourceSlot = UiTexture_AddPaletteFromMemory(miniWorldGraTextureId, gWorldMapMiniRuntimeState->notRuleFileDataAddress, gWorldMapMiniRuntimeState->notRuleFileBytes);
    gWorldMapMiniRuntimeState->notRuleSelectedResourceSlot = UiTexture_AddPaletteFromMemory(miniWorldGraTextureId, gWorldMapMiniRuntimeState->notRuleSelectedFileDataAddress, gWorldMapMiniRuntimeState->notRuleSelectedFileBytes);
    gWorldMapMiniRuntimeState->ruleResourceSlot = UiTexture_AddPaletteFromMemory(miniWorldGraTextureId, gWorldMapMiniRuntimeState->ruleFileDataAddress, gWorldMapMiniRuntimeState->ruleFileBytes);
    gWorldMapMiniRuntimeState->ruleSelectedResourceSlot = UiTexture_AddPaletteFromMemory(miniWorldGraTextureId, gWorldMapMiniRuntimeState->ruleSelectedFileDataAddress, gWorldMapMiniRuntimeState->ruleSelectedFileBytes);
w5:
    if (UiTexture_PollTransfers(miniWorldGraTextureId, 0) == 0) { task->yieldCallback(1); goto w5; }
    Mem_Free(gWorldMapMiniRuntimeState->notRuleFileDataAddress);
    Mem_Free(gWorldMapMiniRuntimeState->notRuleSelectedFileDataAddress);
    Mem_Free(gWorldMapMiniRuntimeState->ruleFileDataAddress);
    Mem_Free(gWorldMapMiniRuntimeState->ruleSelectedFileDataAddress);
    selectedAreaId = SaveData_GetByteVariable(0x16);
    worldData = Auction_GetSavedState();
    if (gWorldMapMiniReturnSceneSubmode == 2) {
        gWorldMapMiniRuntimeState->characterRegionBackup = Mem_AllocFromHeap(6, 0x1000, 3, 1);
        gWorldMapMiniRuntimeState->characterPrefixBackup = Mem_AllocFromHeap(6, 0x400, 3, 1);
        gWorldMapMiniRuntimeState->nextCharacterPrefixBackup = Mem_AllocFromHeap(6, 0x400, 3, 1);
        memcpy(gWorldMapMiniRuntimeState->characterRegionBackup, gWorldMapMiniRuntimeState->subBgCharacterData + 0x6000, 0x1000);
        memcpy(gWorldMapMiniRuntimeState->characterPrefixBackup, gWorldMapMiniRuntimeState->subBgCharacterData + 0x6000, 0x400);
        memcpy(gWorldMapMiniRuntimeState->nextCharacterPrefixBackup, gWorldMapMiniRuntimeState->subBgCharacterData + 0x7000, 0x400);
        gWorldMapMiniRuntimeState->areaGroupIndex = Auction_GetAssignmentGroupIndex(selectedAreaId);
        gAuctionSelectedAreaId = ((s8 *)(worldData + gWorldMapMiniRuntimeState->areaGroupIndex * 5))[0x74];
    } else {
        if (selectedAreaId == 0x14) selectedAreaId = 2;
        gAuctionSelectedAreaId = selectedAreaId;
    }
    gWorldMapMiniRuntimeState->hoverAreaId = 0;
    gWorldMapMiniRuntimeState->cachedHoverAreaId = -1;
    gWorldMapMiniRuntimeState->cachedInfoAreaId = -1;
    gWorldMapMiniRuntimeState->lastInputAreaId = -1;
    gWorldMapMiniRuntimeState->hoverSoundPrimed = 0;
    gWorldMapMiniRuntimeState->baseWindowId = UiObj_Create(0, 0x7c, WorldMapMini_HandleBaseWindowMessage, 0);
    gWorldMapMiniRuntimeState->areaMapWindowId = UiObj_Create(0, 0x7c, WorldMapMini_HandleAreaMapMessage, 0);
    gWorldMapMiniRuntimeState->areaInfoWindowId = UiObj_Create(0, 0x7c, WorldMapMini_HandleAreaInfoWindowMessage, 0);
    if (gWorldMapMiniReturnSceneSubmode == 2) {
        WorldMapMini_LoadDetailItemIconTiles(task);
        WorldMapMini_RebuildDetailContent(gWorldMapMiniRuntimeState->f260);
        WorldMapMini_QueueSubBgGraphicsAndWait(task);
        *(s32 *)((u8 *)gWorldMapMiniRuntimeState + 0x444) = WorldMapMini_CreateSpriteEntry(0, 0xb, 0x40, 0, 0);
    }
    Task_SetPostCallback(task, WorldMapMini_UpdateEffectTransformsAndSprites);
    task->yieldCallback(2);
    x = gAuctionSelectedAreaId;
    areaRectStateBase = (u8 *)gWorldMapMiniRuntimeState + x * 8;
    x = *(s16 *)(areaRectStateBase + 0x54) + *(s16 *)(areaRectStateBase + 0x58) / 2;
    cursorCenterY = *(s16 *)(areaRectStateBase + 0x56) + *(s16 *)(areaRectStateBase + 0x5a) / 2;
    UiTextPanel_AcquireGroup();
    UiTextPanel_SetGroupOffset(2, 0, 0x70);
    UiTextPanel_Show(0, 0x80, 0x23de, 0);
    WorldMapMini_UpdateAreaText(0);
    cursorEffect = WorldMapMini_AllocateEffectSlot();
    gWorldMapMiniRuntimeState->cursorEffect = cursorEffect;
    *(s32 *)(cursorEffect + 0x40) = x;
    *(s32 *)(cursorEffect + 0x44) = cursorCenterY;
    *(s32 *)(cursorEffect + 0x38) = 0;
    *(s32 *)(cursorEffect + 4) = EfxCommon_CreateInstanceHandleThunk(4, cursorEffect + 8, cursorEffect + 0x48);
    EfxCommon_StartCachedInstanceSequenceFromByteId(*(s32 *)(cursorEffect + 4), 1);
w6:
    if (FileEntry_AreAllDone() == 0) { task->yieldCallback(1); goto w6; }
    FileEntry_SetReadChunkSize(0x800);
    Auction_RunScreenFade(task, 0);
}
