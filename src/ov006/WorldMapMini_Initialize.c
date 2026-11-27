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
    s32 f0, f4, f8, projectionTaskId, f10, f14, systemLayoutId, mapLayoutId;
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
    u16 s10c;
    u16 s10e;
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
extern WorldMapMiniInitStateView *data_ov006_02136200;
extern u16 data_ov006_02136100;
extern s8 data_021318a6;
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
    s32 x, y;
    u8 *areaRectStateBase;
    u8 *cursorEffect;

w0:
    if (FileEntry_AreAllDone() == 0) { task->yieldCallback(1); goto w0; }
    FileEntry_SetReadChunkSize(0x40000);
    data_ov006_02136200 = Mem_AllocFromHeap(6, 0x5d8, 3, 1);
    MI_CpuFill8(data_ov006_02136200, 0, 0x5d8);
    data_ov006_02136200->f248 = -1;
    data_ov006_02136200->hoverTextId = -1;
    {
        u16 *stateWords = Scene_GetPreviousState();
        u16 previousStateWord0 = stateWords[0];
        u16 previousStateWord1 = stateWords[1];
        u32 xx;
        stateWords = (u16 *)((u8 *)data_ov006_02136200 + 0x100);
        stateWords[6] = previousStateWord0;
        stateWords[7] = previousStateWord1;
        xx = ((u16 *)((u8 *)data_ov006_02136200 + 0x100))[7];
        data_ov006_02136100 = xx;
        if (xx != 2 && xx != 6) data_ov006_02136100 = 6;
    }
    Graphics_ConfigureDisplayLayout(8);
    if (data_ov006_02136100 == 2) Bg_ConfigureSubLayout(3);
    GraphicsHeap_Init(6);
    Scene_InitializeUiResources(6);
    Efx_InitializeSceneRuntime();
    data_ov006_02136200->f0 = Task_Create(6, Scene_UpdateUiTask, 0, 0xa9);
    data_ov006_02136200->f4 = Task_Create(6, Scene_DrawUiTask, 0, 0xad);
    data_ov006_02136200->f8 = Task_Create(6, GraphicsTransferQueue_FreeDeferredSourcesTask, 0, 0xb0);
    data_ov006_02136200->projectionTaskId = Task_Create(6, Scene3D_SetupProjection, 0, 0xab);
    data_ov006_02136200->f10 = Task_Create(6, Efx_UpdateFrameTask, 0, 0xa8);
    data_ov006_02136200->f14 = Task_Create(6, Graphics_SubmitFrameCommandsTask, 0, 0xac);
    switch (data_ov006_02136100) {
    case 2:
        WorldMapMini_BeginSubBgGraphicsLoad(6);
        {
            WorldMapMiniInitStateView *state = data_ov006_02136200;
            MI_CpuFill8(state->subObjSpriteResource, 0, 0x28);
            *(s32 *)(state->subObjSpriteResource + 0x1c) = -1;
            *(s32 *)(state->subObjSpriteResource + 0x20) = 5;
            MenuGraphics_BeginResourceLoad(data_ov006_02136200->subObjSpriteResource, 0x52, 2);
        }
        {
            u8 *g = (u8 *)data_ov006_02136200 + 0x158;
            MI_CpuFill8(g + 0x400, 0, 0x24);
            *(s32 *)(g + 0x418) = -1;
            *(s32 *)(g + 0x41c) = 5;
            MenuGraphics_BeginResourceLoad((u8 *)data_ov006_02136200 + 0x558, 0x51, 2);
        }
    w1:
        if (MenuGraphics_FinishSpriteLoad(data_ov006_02136200->subObjSpriteResource) == 0
            || MenuGraphics_FinishResourceLoad((u8 *)data_ov006_02136200 + 0x558) == 0) {
            task->yieldCallback(1);
            goto w1;
        }
        MenuGraphics_QueueSubObjTextures(data_ov006_02136200->subObjSpriteResource);
        MenuGraphics_QueueSubObjPalette((u8 *)data_ov006_02136200 + 0x558);
    w2:
        if (MenuGraphics_PollSpriteTextureTransfer(data_ov006_02136200->subObjSpriteResource) == 0
            || MenuGraphics_PollPaletteTransfer((u8 *)data_ov006_02136200 + 0x558) == 0) {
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
    data_ov006_02136200->foundation4bitTextureId = UiTexture_GetOrLoad(0, gWorldMapMiniAucFoundation4bitTextureName, 3, 0);
    UiTexture_GetOrLoad(0, gWorldMapMiniAucFoundationTextureName, 3, 0);
    UiTexture_GetOrLoad(0, gWorldMapMiniComSignalTextureName, 2, 0);
    data_ov006_02136200->systemLayoutId = UiLayout_Load(gWorldMapMiniAucSysLayoutName, 1);
    data_ov006_02136200->mapLayoutId = UiLayout_Load(gWorldMapMiniMiniMapLayoutName, 1);
    gUiWindowSharedHelpLayoutResource = UiLayout_Load(gWorldMapMiniHelpLayoutName, 2);
w3:
    if (UiResource_AreLoadsComplete() == 0) { task->yieldCallback(1); goto w3; }
    miniWorldFileEntry = FileEntry_OpenAndRead(gWorldMapMiniWorldMiniPath, 6);
    data_ov006_02136200->miniWorldDataAddress = miniWorldFileEntry->dataAddress;
    notRuleFileEntry = FileEntry_OpenAndRead(gWorldMapMiniSsNotRulePalettePath, 6);
    notRuleSelectedFileEntry = FileEntry_OpenAndRead(gWorldMapMiniSsNotRuleSelPalettePath, 6);
    ruleFileEntry = FileEntry_OpenAndRead(gWorldMapMiniSsRulePalettePath, 6);
    ruleSelectedFileEntry = FileEntry_OpenAndRead(gWorldMapMiniSsRuleSelPalettePath, 6);
    data_ov006_02136200->notRuleFileDataAddress = notRuleFileEntry->dataAddress;
    data_ov006_02136200->notRuleFileBytes = FileEntry_GetSize(notRuleFileEntry);
    data_ov006_02136200->notRuleSelectedFileDataAddress = notRuleSelectedFileEntry->dataAddress;
    data_ov006_02136200->notRuleSelectedFileBytes = FileEntry_GetSize(notRuleSelectedFileEntry);
    data_ov006_02136200->ruleFileDataAddress = ruleFileEntry->dataAddress;
    data_ov006_02136200->ruleFileBytes = FileEntry_GetSize(ruleFileEntry);
    data_ov006_02136200->ruleSelectedFileDataAddress = ruleSelectedFileEntry->dataAddress;
    data_ov006_02136200->ruleSelectedFileBytes = FileEntry_GetSize(ruleSelectedFileEntry);
w4:
    if (FileEntry_AreAllDone() == 0 || SystemData_PollLoads() == 0) { task->yieldCallback(1); goto w4; }
    FileEntry_Close(miniWorldFileEntry);
    FileEntry_Close(notRuleFileEntry);
    FileEntry_Close(notRuleSelectedFileEntry);
    FileEntry_Close(ruleFileEntry);
    FileEntry_Close(ruleSelectedFileEntry);
    data_ov006_02136200->firstGroupRecordAddress = Auction_GetGroupRecord(0);
    data_ov006_02136200->notRuleResourceSlot = UiTexture_AddPaletteFromMemory(miniWorldGraTextureId, data_ov006_02136200->notRuleFileDataAddress, data_ov006_02136200->notRuleFileBytes);
    data_ov006_02136200->notRuleSelectedResourceSlot = UiTexture_AddPaletteFromMemory(miniWorldGraTextureId, data_ov006_02136200->notRuleSelectedFileDataAddress, data_ov006_02136200->notRuleSelectedFileBytes);
    data_ov006_02136200->ruleResourceSlot = UiTexture_AddPaletteFromMemory(miniWorldGraTextureId, data_ov006_02136200->ruleFileDataAddress, data_ov006_02136200->ruleFileBytes);
    data_ov006_02136200->ruleSelectedResourceSlot = UiTexture_AddPaletteFromMemory(miniWorldGraTextureId, data_ov006_02136200->ruleSelectedFileDataAddress, data_ov006_02136200->ruleSelectedFileBytes);
w5:
    if (UiTexture_PollTransfers(miniWorldGraTextureId, 0) == 0) { task->yieldCallback(1); goto w5; }
    Mem_Free(data_ov006_02136200->notRuleFileDataAddress);
    Mem_Free(data_ov006_02136200->notRuleSelectedFileDataAddress);
    Mem_Free(data_ov006_02136200->ruleFileDataAddress);
    Mem_Free(data_ov006_02136200->ruleSelectedFileDataAddress);
    selectedAreaId = SaveData_GetByteVariable(0x16);
    worldData = Auction_GetSavedState();
    if (data_ov006_02136100 == 2) {
        data_ov006_02136200->characterRegionBackup = Mem_AllocFromHeap(6, 0x1000, 3, 1);
        data_ov006_02136200->characterPrefixBackup = Mem_AllocFromHeap(6, 0x400, 3, 1);
        data_ov006_02136200->nextCharacterPrefixBackup = Mem_AllocFromHeap(6, 0x400, 3, 1);
        memcpy(data_ov006_02136200->characterRegionBackup, data_ov006_02136200->subBgCharacterData + 0x6000, 0x1000);
        memcpy(data_ov006_02136200->characterPrefixBackup, data_ov006_02136200->subBgCharacterData + 0x6000, 0x400);
        memcpy(data_ov006_02136200->nextCharacterPrefixBackup, data_ov006_02136200->subBgCharacterData + 0x7000, 0x400);
        data_ov006_02136200->areaGroupIndex = Auction_GetAssignmentGroupIndex(selectedAreaId);
        data_021318a6 = ((s8 *)(worldData + data_ov006_02136200->areaGroupIndex * 5))[0x74];
    } else {
        if (selectedAreaId == 0x14) selectedAreaId = 2;
        data_021318a6 = selectedAreaId;
    }
    data_ov006_02136200->hoverAreaId = 0;
    data_ov006_02136200->cachedHoverAreaId = -1;
    data_ov006_02136200->cachedInfoAreaId = -1;
    data_ov006_02136200->lastInputAreaId = -1;
    data_ov006_02136200->hoverSoundPrimed = 0;
    data_ov006_02136200->baseWindowId = UiObj_Create(0, 0x7c, WorldMapMini_HandleBaseWindowMessage, 0);
    data_ov006_02136200->areaMapWindowId = UiObj_Create(0, 0x7c, WorldMapMini_HandleAreaMapMessage, 0);
    data_ov006_02136200->areaInfoWindowId = UiObj_Create(0, 0x7c, WorldMapMini_HandleAreaInfoWindowMessage, 0);
    if (data_ov006_02136100 == 2) {
        WorldMapMini_LoadDetailItemIconTiles(task);
        WorldMapMini_RebuildDetailContent(data_ov006_02136200->f260);
        WorldMapMini_QueueSubBgGraphicsAndWait(task);
        *(s32 *)((u8 *)data_ov006_02136200 + 0x444) = WorldMapMini_CreateSpriteEntry(0, 0xb, 0x40, 0, 0);
    }
    Task_SetPostCallback(task, WorldMapMini_UpdateEffectTransformsAndSprites);
    task->yieldCallback(2);
    x = data_021318a6;
    areaRectStateBase = (u8 *)data_ov006_02136200 + x * 8;
    x = *(s16 *)(areaRectStateBase + 0x54) + *(s16 *)(areaRectStateBase + 0x58) / 2;
    y = *(s16 *)(areaRectStateBase + 0x56) + *(s16 *)(areaRectStateBase + 0x5a) / 2;
    UiTextPanel_AcquireGroup();
    UiTextPanel_SetGroupOffset(2, 0, 0x70);
    UiTextPanel_Show(0, 0x80, 0x23de, 0);
    WorldMapMini_UpdateAreaText(0);
    cursorEffect = WorldMapMini_AllocateEffectSlot();
    data_ov006_02136200->cursorEffect = cursorEffect;
    *(s32 *)(cursorEffect + 0x40) = x;
    *(s32 *)(cursorEffect + 0x44) = y;
    *(s32 *)(cursorEffect + 0x38) = 0;
    *(s32 *)(cursorEffect + 4) = EfxCommon_CreateInstanceHandleThunk(4, cursorEffect + 8, cursorEffect + 0x48);
    EfxCommon_StartCachedInstanceSequenceFromByteId(*(s32 *)(cursorEffect + 4), 1);
w6:
    if (FileEntry_AreAllDone() == 0) { task->yieldCallback(1); goto w6; }
    FileEntry_SetReadChunkSize(0x800);
    Auction_RunScreenFade(task, 0);
}
