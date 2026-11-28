#include "types.h"

typedef struct TaskCallbackAccess {
    u8 pad[0xc];
    void (*taskCallback)(s32);
} TaskCallbackAccess;

typedef struct FileReadBufferAccess {
    u8 pad[0x10];
    s32 readBuffer;
} FileReadBufferAccess;

typedef struct AirLineTextureFileAccess {
    s16 width;
    s16 height;
    s8 textureFormat;
    u8 pad5;
    s16 paletteByteCount;
    s32 paletteByteOffset;
    u8 padc[4];
    u8 pixelDataPrefix[1];
} AirLineTextureFileAccess;

typedef struct WorldMapPointAccess { s16 x, y; } WorldMapPointAccess;
typedef struct WorldMapPointTableAccess { u8 pad[8]; WorldMapPointAccess points[1]; } WorldMapPointTableAccess;

typedef struct TextureCreateDescriptorAccess {
    s16 a, width, height;
    s8 textureFormat, e;
} TextureCreateDescriptorAccess;

typedef struct WorldMapEffectSlotAccess {
    u8 pad0[2];
    s16 transformMode;
    s32 positionX;
    s32 positionY;
    u8 padc[4];
    s32 effectHandle;
    u8 transformMatrix[0x44 - 0x14];
    s32 scale;
    s32 depth;
    u8 f4c[0x54 - 0x4c];
    s32 horizontalScaleMultiplier;
} WorldMapEffectSlotAccess;

typedef struct WorldMapInitAccess {
    u8 pad0[0xc0];
    s32 selectPaletteData, normalPaletteData, locaPaletteData, worldBackPaletteData, worldBack2PaletteData, worldMiniData;
    WorldMapPointTableAccess *worldPointTable;
    u8 paddc[0xe4 - 0xdc];
    s32 shipLineData, airLineTexture, scrollX, scrollY;
    u8 padf4[0xfc - 0xf4];
    u8 selectedPaletteSlot, normalPaletteSlot, locaPaletteSlot, mapUnderPaletteSlot;
    s16 cursorAreaId, viewAreaId;
    u8 pad104[0x110 - 0x104];
    u32 zoomBits;
    u8 pad114[0x13c - 0x114];
    s32 areaNodeRanges, nodeDefinitions, mapViewWindow, areaTextureWindow, f14c, f150, f154, f158, f15c;
    u8 pad160[4];
    s32 nodeInfoPanel, areaInfoPanel, areaViewOverlayWindow, airLineWindow, menuButton, worldGraTexture, worldWinTexture, weatherWinTexture, mapUnderTexture, areaWeatherTexture, worldGraLayoutResource;
    s32 sceneUiUpdateTask, sceneUiDrawTask, deferredTransferFreeTask, sceneProjectionSetupTask, effectUpdateTask, rootTreeUpdateTask, rootTreeRenderTask, graphicsSubmitTask;
    u8 pad1b0[0x1bc - 0x1b0];
    WorldMapEffectSlotAccess *cursorEffectSlot;
    WorldMapEffectSlotAccess *markerEffectSlot;
    u8 pad1c4[0x2d8 - 0x1c4];
    s32 requestedMarkerSequence, cachedMarkerSequence;
    u8 pad2e0[0x837c - 0x2e0];
    s16 textObjectId;
    u8 pad837e[0x8388 - 0x837e];
    s16 nodeLabelTextObjectId;
    u8 pad838a[0x8393 - 0x838a];
    u8 b8393;
    s32 f8394;
    s32 f8398;
    u8 pad839c[0x8470 - 0x839c];
    s32 backgroundSoundPlayerHandle;
    u8 pad8474[0x8880 - 0x8474];
    s16 airLineMapX, airLineMapY, airLineFullWidth, airLineHeight;
} WorldMapInitAccess;

extern WorldMapInitAccess *gWorldMap;
extern s32 gUiWindowSharedHelpLayoutResource;
extern s8 gWorldMapAreaPointIndices[];
extern u8 gWorldMapWinSys1TextureName[], gWorldMapWinSys2TextureName[], gWorldMapWinSys3TextureName[], gWorldMapWinMiskTextureName[];
extern u8 gWorldMapWinEventTextureName[], gWorldMapComFigureTextureName[], gWorldMapComSignalTextureName[], gWorldMapWinTitleTextureName[];
extern u8 gWorldMapMapUnderTextureName[], gWorldMapWorldGraTextureName[], gWorldMapWorldWinTextureName[], gWorldMapWeatherWinTextureName[];
extern u8 gWorldMapEriaWeatherTextureName[], gWorldMapWorldGraLayoutName[], gWorldMapHelpLayoutName[];
extern u8 gWorldMapSSelectPalettePath[], gWorldMapS01PalettePath[], gWorldMapSLocaPalettePath[], gWorldMapWolrdBackPalettePath[];
extern u8 gWorldMapWolrdBack2PalettePath[], gWorldMapWorldMiniPath[], gWorldMapWorldPath[], gWorldMapShipLinePath[];
extern u8 gWorldMapAirLine2TexturePath[], gWorldMapAirLine1TexturePath[], gWorldMapAirLineTextureKey[];

extern s32 FileEntry_AreAllDone(void);
extern void FileEntry_SetReadChunkSize(s32);
extern void Graphics_ConfigureDisplayLayout(s32);
extern void GraphicsHeap_Init(s32);
extern void Scene_InitializeUiResources(s32);
extern void Efx_InitializeSceneRuntime(void);
extern void *Mem_AllocFromHeap(s32, s32, s32, s32);
extern void MI_CpuFill8(void *, s32, s32);
extern s32 Task_Create(s32, void *, s32, s32);
extern void Scene_UpdateUiTask(void);
extern void Scene_DrawUiTask(void);
extern void GraphicsTransferQueue_FreeDeferredSourcesTask(void);
extern void Scene3D_SetupProjection(void);
extern void Efx_UpdateFrameTask(void);
extern void UiObj_UpdateRootTreesTask(void);
extern void UiObj_RenderOrthographicRootTreesTask(void);
extern void Graphics_SubmitFrameCommandsTask(void);
extern void EventScript_CreateQueueTask(s32);
extern s32 UiTexture_GetOrLoad(s32, void *, s32, s32);
extern s32 UiLayout_Load(void *, s32);
extern s32 UiResource_AreLoadsComplete(void);
extern s32 SaveData_GetByteVariable(s32);
extern FileReadBufferAccess *FileEntry_OpenAndRead(void *, s32);
extern s32 EventScript_GetWorldMapShipLineTravelMode(void);
extern s32 FileEntry_GetSize(FileReadBufferAccess *);
extern void FileEntry_Close(FileReadBufferAccess *);
extern u8 UiTexture_AddPaletteFromMemory(s32, s32, s32);
extern s32 UiTexture_PollTransfers(s32, s32);
extern s32 UiTexture_CreateFromPixelBuffer(void *, void *, void *, s32);
extern void Mem_Free(void *);
extern s32 UiObj_Create(s32, s32, void *, s32);
extern void UiObj_ShowTree(s32);
extern void SystemData_LoadTable(s32, s32);
extern void Auction_RequestSharedDataTables(void);
extern s32 SystemData_PollLoads(void);
extern void UiTextPanel_AcquireGroup(void);
extern void MenuWidget_ProcessDeferredEntryStateUpdates(void);
extern s32 SystemData_GetWorldMapAreaNodeRange(s32);
extern s32 SystemData_GetWorldMapNodeDefinition(s32);
extern void WorldMap_SetNodeInfoPanelVisible(s32);
extern void WorldMap_SetAreaInfoPanelVisible(s32);
extern WorldMapEffectSlotAccess *WorldMap_AllocateEffectSlot(void);
extern s32 EfxCommon_CreateInstanceHandleThunk(s32, void *, void *);
extern void EfxCommon_StartCachedInstanceSequenceFromByteId(s32, s32);
extern void WorldMap_SetMenuButtonVisible(s32);
extern u32 UiWindow_PreparePendingEntryResultFlags(void);
extern s32 EventAudio_LoadMidi(s32);
extern s32 SndPlayer_FinishArchiveLoad(s32);
extern void WorldMap_ResetMarkerToCurrentArea(void);
extern void WorldMap_ResetCursorToArea(s32, s32);
extern void Task_SetPostCallback(void *, void *);
extern void SndPlayer_Start(s32, s32);
extern void WorldMap_HandleAirLineMessage(void);
extern void WorldMap_HandleMapViewMessage(void);
extern void WorldMap_HandleAreaTextureMessage(void);
extern void WorldMap_HandleAreaViewOverlayMessage(void);
extern void WorldMap_HandleLayoutBMessage(void);
extern void WorldMap_HandleAreaViewLayoutCMessage(void);
extern void WorldMap_HandleAreaViewLayoutDMessage(void);
extern void WorldMap_HandleAreaViewLayoutEMessage(void);
extern void WorldMap_HandleAreaViewLayoutFMessage(void);
extern void WorldMap_HandleNodeInfoPanelMessage(void);
extern void WorldMap_HandleAreaInfoPanelMessage(void);
extern void WorldMap_HandleMenuButtonMessage(void);
extern void WorldMap_UpdateEffectTransformsAndTextPosition(void);

#define WAIT(c) for (;;) { if (c) break; self->taskCallback(1); }

#pragma opt_propagation off
void WorldMap_Init(TaskCallbackAccess *self)
{
    u8 *textureName;
    FileReadBufferAccess *selectPaletteFile, *normalPaletteFile, *locaPaletteFile, *worldBack2PaletteFile, *worldBackPaletteFile, *worldMiniFile, *worldPointFile, *shipLineFile, *airLineTextureFile;
    s32 selectPaletteFileBytes, normalPaletteFileBytes, locaPaletteFileBytes, worldBackPaletteFileBytes;
    AirLineTextureFileAccess *airLineTextureData;
    WorldMapEffectSlotAccess *effectSlot;
    TextureCreateDescriptorAccess textureDescriptor;

    WAIT(FileEntry_AreAllDone());
    FileEntry_SetReadChunkSize(0x40000);
    Graphics_ConfigureDisplayLayout(3);
    GraphicsHeap_Init(4);
    Scene_InitializeUiResources(4);
    Efx_InitializeSceneRuntime();
    gWorldMap = Mem_AllocFromHeap(6, 0x8dc4, 3, 1);
    MI_CpuFill8(gWorldMap, 0, 0x8dc4);
    gWorldMap->textObjectId = -1;
    gWorldMap->nodeLabelTextObjectId = -1;
    gWorldMap->f8394 = -1;
    gWorldMap->b8393 = 0;
    gWorldMap->f8398 = -1;
    gWorldMap->sceneUiUpdateTask = Task_Create(6, Scene_UpdateUiTask, 0, 0xa8);
    gWorldMap->sceneUiDrawTask = Task_Create(6, Scene_DrawUiTask, 0, 0xac);
    gWorldMap->deferredTransferFreeTask = Task_Create(6, GraphicsTransferQueue_FreeDeferredSourcesTask, 0, 0xae);
    gWorldMap->sceneProjectionSetupTask = Task_Create(6, Scene3D_SetupProjection, 0, 0xaa);
    gWorldMap->effectUpdateTask = Task_Create(6, Efx_UpdateFrameTask, 0, 0xa7);
    gWorldMap->rootTreeUpdateTask = Task_Create(6, UiObj_UpdateRootTreesTask, 0, 0xa6);
    gWorldMap->rootTreeRenderTask = Task_Create(6, UiObj_RenderOrthographicRootTreesTask, 0, 0xa9);
    gWorldMap->graphicsSubmitTask = Task_Create(6, Graphics_SubmitFrameCommandsTask, 0, 0xab);
    EventScript_CreateQueueTask(0x82);
    textureName = gWorldMapWinSys1TextureName;
    UiTexture_GetOrLoad(0, textureName, 2, 0);
    textureName = gWorldMapWinSys2TextureName;
    UiTexture_GetOrLoad(0, textureName, 2, 0);
    textureName = gWorldMapWinSys3TextureName;
    UiTexture_GetOrLoad(0, textureName, 2, 0);
    textureName = gWorldMapWinMiskTextureName;
    UiTexture_GetOrLoad(0, textureName, 2, 0);
    textureName = gWorldMapWinEventTextureName;
    UiTexture_GetOrLoad(0, textureName, 2, 0);
    textureName = gWorldMapComFigureTextureName;
    UiTexture_GetOrLoad(0, textureName, 2, 0);
    textureName = gWorldMapComSignalTextureName;
    UiTexture_GetOrLoad(0, textureName, 2, 0);
    textureName = gWorldMapWinTitleTextureName;
    UiTexture_GetOrLoad(0, textureName, 3, 0);
    gWorldMap->mapUnderTexture = UiTexture_GetOrLoad(0, gWorldMapMapUnderTextureName, 1, 0);
    gWorldMap->worldGraTexture = UiTexture_GetOrLoad(0, gWorldMapWorldGraTextureName, 1, 0);
    gWorldMap->worldWinTexture = UiTexture_GetOrLoad(0, gWorldMapWorldWinTextureName, 2, 0);
    gWorldMap->weatherWinTexture = UiTexture_GetOrLoad(0, gWorldMapWeatherWinTextureName, 2, 0);
    gWorldMap->areaWeatherTexture = UiTexture_GetOrLoad(0, gWorldMapEriaWeatherTextureName, 2, 0);
    gWorldMap->worldGraLayoutResource = UiLayout_Load(gWorldMapWorldGraLayoutName, 1);
    gUiWindowSharedHelpLayoutResource = UiLayout_Load(gWorldMapHelpLayoutName, 2);
    WAIT(UiResource_AreLoadsComplete());
    gWorldMap->cursorAreaId = SaveData_GetByteVariable(0x16);
    gWorldMap->viewAreaId = gWorldMap->cursorAreaId;
    gWorldMap->zoomBits = 0x3f800000;
    gWorldMap->scrollX = 0;
    gWorldMap->scrollY = 0;
    selectPaletteFile = FileEntry_OpenAndRead(gWorldMapSSelectPalettePath, 6);
    normalPaletteFile = FileEntry_OpenAndRead(gWorldMapS01PalettePath, 6);
    locaPaletteFile = FileEntry_OpenAndRead(gWorldMapSLocaPalettePath, 6);
    worldBackPaletteFile = FileEntry_OpenAndRead(gWorldMapWolrdBackPalettePath, 6);
    worldBack2PaletteFile = FileEntry_OpenAndRead(gWorldMapWolrdBack2PalettePath, 6);
    worldMiniFile = FileEntry_OpenAndRead(gWorldMapWorldMiniPath, 6);
    worldPointFile = FileEntry_OpenAndRead(gWorldMapWorldPath, 6);
    if (EventScript_GetWorldMapShipLineTravelMode() != 0) {
        shipLineFile = FileEntry_OpenAndRead(gWorldMapShipLinePath, 6);
        if (gWorldMap->cursorAreaId == 9) {
            airLineTextureFile = FileEntry_OpenAndRead(gWorldMapAirLine2TexturePath, 6);
        } else {
            airLineTextureFile = FileEntry_OpenAndRead(gWorldMapAirLine1TexturePath, 6);
        }
    } else {
        shipLineFile = 0;
        airLineTextureFile = shipLineFile;
    }
    selectPaletteFileBytes = FileEntry_GetSize(selectPaletteFile);
    normalPaletteFileBytes = FileEntry_GetSize(normalPaletteFile);
    locaPaletteFileBytes = FileEntry_GetSize(locaPaletteFile);
    worldBackPaletteFileBytes = FileEntry_GetSize(worldBackPaletteFile);
    FileEntry_GetSize(worldBack2PaletteFile);
    gWorldMap->selectPaletteData = selectPaletteFile->readBuffer;
    gWorldMap->normalPaletteData = normalPaletteFile->readBuffer;
    gWorldMap->locaPaletteData = locaPaletteFile->readBuffer;
    gWorldMap->worldBackPaletteData = worldBackPaletteFile->readBuffer;
    gWorldMap->worldBack2PaletteData = worldBack2PaletteFile->readBuffer;
    gWorldMap->worldMiniData = worldMiniFile->readBuffer;
    gWorldMap->worldPointTable = (WorldMapPointTableAccess *)worldPointFile->readBuffer;
    if (shipLineFile == 0) {
        airLineTextureData = 0;
        gWorldMap->shipLineData = (s32)airLineTextureData;
    } else {
        gWorldMap->shipLineData = shipLineFile->readBuffer;
        airLineTextureData = (AirLineTextureFileAccess *)airLineTextureFile->readBuffer;
    }
    WAIT(FileEntry_AreAllDone());
    FileEntry_Close(selectPaletteFile);
    FileEntry_Close(normalPaletteFile);
    FileEntry_Close(locaPaletteFile);
    FileEntry_Close(worldBackPaletteFile);
    FileEntry_Close(worldBack2PaletteFile);
    FileEntry_Close(worldMiniFile);
    FileEntry_Close(worldPointFile);
    if (shipLineFile != 0) {
        FileEntry_Close(shipLineFile);
        FileEntry_Close(airLineTextureFile);
    }
    gWorldMap->selectedPaletteSlot = UiTexture_AddPaletteFromMemory(gWorldMap->worldGraTexture, gWorldMap->selectPaletteData, selectPaletteFileBytes);
    gWorldMap->normalPaletteSlot = UiTexture_AddPaletteFromMemory(gWorldMap->worldGraTexture, gWorldMap->normalPaletteData, normalPaletteFileBytes);
    gWorldMap->locaPaletteSlot = UiTexture_AddPaletteFromMemory(gWorldMap->worldGraTexture, gWorldMap->locaPaletteData, locaPaletteFileBytes);
    gWorldMap->mapUnderPaletteSlot = UiTexture_AddPaletteFromMemory(gWorldMap->mapUnderTexture, gWorldMap->worldBackPaletteData, worldBackPaletteFileBytes);
    for (;;) {
        if (UiTexture_PollTransfers(gWorldMap->worldGraTexture, 0) != 0 && UiTexture_PollTransfers(gWorldMap->mapUnderTexture, 0) != 0) break;
        self->taskCallback(1);
    }
    if (shipLineFile != 0) {
        u8 *paletteData;
        s32 off;
        textureDescriptor.a = 0;
        textureDescriptor.width = airLineTextureData->width;
        textureDescriptor.height = airLineTextureData->height;
        textureDescriptor.textureFormat = airLineTextureData->textureFormat;
        textureDescriptor.e = 1;
        paletteData = airLineTextureData->pixelDataPrefix;
        paletteData += airLineTextureData->paletteByteOffset;
        gWorldMap->airLineTexture = UiTexture_CreateFromPixelBuffer(&textureDescriptor, airLineTextureData->pixelDataPrefix, gWorldMapAirLineTextureKey, 1);
        UiTexture_AddPaletteFromMemory(gWorldMap->airLineTexture, (s32)paletteData, airLineTextureData->paletteByteCount);
        WAIT(UiResource_AreLoadsComplete());
        {
            s32 areaPointIndex;
            WorldMapPointAccess *pts;
            s32 areaPointX;
            pts = gWorldMap->worldPointTable->points;
            areaPointIndex = gWorldMapAreaPointIndices[9];
            areaPointX = pts[areaPointIndex].x;
            pts = &pts[areaPointIndex];
            gWorldMap->airLineMapX = areaPointX - 4;
            gWorldMap->airLineMapY = pts->y - airLineTextureData->height + 4;
        }
        gWorldMap->airLineFullWidth = 0xc8;
        gWorldMap->airLineHeight = airLineTextureData->height;
        Mem_Free(airLineTextureData);
        gWorldMap->airLineWindow = UiObj_Create(0, 0x7c, WorldMap_HandleAirLineMessage, 0);
        UiObj_ShowTree(gWorldMap->airLineWindow);
    }
    SystemData_LoadTable(8, -1);
    SystemData_LoadTable(9, -1);
    SystemData_LoadTable(0xb, -1);
    SystemData_LoadTable(0xa, -1);
    Auction_RequestSharedDataTables();
    WAIT(SystemData_PollLoads());
    UiTextPanel_AcquireGroup();
    MenuWidget_ProcessDeferredEntryStateUpdates();
    gWorldMap->areaNodeRanges = SystemData_GetWorldMapAreaNodeRange(0);
    gWorldMap->nodeDefinitions = SystemData_GetWorldMapNodeDefinition(0);
    gWorldMap->mapViewWindow = UiObj_Create(0, 0x7c, WorldMap_HandleMapViewMessage, 0);
    gWorldMap->areaTextureWindow = UiObj_Create(0, 0x7c, WorldMap_HandleAreaTextureMessage, 0);
    gWorldMap->areaViewOverlayWindow = UiObj_Create(0, 0x7c, WorldMap_HandleAreaViewOverlayMessage, 0);
    gWorldMap->f14c = UiObj_Create(0, 0x7c, WorldMap_HandleLayoutBMessage, 0);
    gWorldMap->f150 = UiObj_Create(0, 0x7c, WorldMap_HandleAreaViewLayoutCMessage, 0);
    gWorldMap->f154 = UiObj_Create(0, 0x7c, WorldMap_HandleAreaViewLayoutDMessage, 0);
    gWorldMap->f158 = UiObj_Create(0, 0x7c, WorldMap_HandleAreaViewLayoutEMessage, 0);
    gWorldMap->f15c = UiObj_Create(0, 0x7c, WorldMap_HandleAreaViewLayoutFMessage, 0);
    gWorldMap->nodeInfoPanel = UiObj_Create(0, 0x7c, WorldMap_HandleNodeInfoPanelMessage, 0);
    gWorldMap->areaInfoPanel = UiObj_Create(0, 0x7c, WorldMap_HandleAreaInfoPanelMessage, 0);
    gWorldMap->menuButton = UiObj_Create(0, 0x1c0, WorldMap_HandleMenuButtonMessage, 0);
    UiObj_ShowTree(gWorldMap->mapViewWindow);
    UiObj_ShowTree(gWorldMap->areaTextureWindow);
    UiObj_ShowTree(gWorldMap->f14c);
    UiObj_ShowTree(gWorldMap->f150);
    UiObj_ShowTree(gWorldMap->f154);
    UiObj_ShowTree(gWorldMap->f158);
    UiObj_ShowTree(gWorldMap->f15c);
    UiObj_ShowTree(gWorldMap->nodeInfoPanel);
    UiObj_ShowTree(gWorldMap->areaInfoPanel);
    UiObj_ShowTree(gWorldMap->areaViewOverlayWindow);
    UiObj_ShowTree(gWorldMap->menuButton);
    WorldMap_SetNodeInfoPanelVisible(0);
    WorldMap_SetAreaInfoPanelVisible(0);
    effectSlot = WorldMap_AllocateEffectSlot();
    gWorldMap->cursorEffectSlot = effectSlot;
    effectSlot->scale = 0x1000;
    effectSlot->transformMode = 0;
    effectSlot->positionX = 0;
    effectSlot->positionY = 0;
    effectSlot->depth = 0x15bf0;
    effectSlot->effectHandle = EfxCommon_CreateInstanceHandleThunk(4, effectSlot->transformMatrix, effectSlot->f4c);
    EfxCommon_StartCachedInstanceSequenceFromByteId(effectSlot->effectHandle, 1);
    effectSlot = WorldMap_AllocateEffectSlot();
    gWorldMap->markerEffectSlot = effectSlot;
    effectSlot->scale = 0x1000;
    effectSlot->transformMode = 0;
    effectSlot->positionX = 0;
    effectSlot->positionY = 0;
    if (shipLineFile != 0) {
        effectSlot->depth = 0x15bf0;
        effectSlot->effectHandle = EfxCommon_CreateInstanceHandleThunk(0x10, effectSlot->transformMatrix, effectSlot->f4c);
        EfxCommon_StartCachedInstanceSequenceFromByteId(effectSlot->effectHandle, 1);
        if (gWorldMap->cursorAreaId == 9) effectSlot->horizontalScaleMultiplier = -1; else effectSlot->horizontalScaleMultiplier = 1;
        WorldMap_SetMenuButtonVisible(0);
    } else {
        effectSlot->depth = 0x3adf8;
        effectSlot->effectHandle = EfxCommon_CreateInstanceHandleThunk(1, effectSlot->transformMatrix, effectSlot->f4c);
        EfxCommon_StartCachedInstanceSequenceFromByteId(effectSlot->effectHandle, 1);
        gWorldMap->requestedMarkerSequence = 1;
        gWorldMap->cachedMarkerSequence = gWorldMap->requestedMarkerSequence;
        EfxCommon_StartCachedInstanceSequenceFromByteId(effectSlot->effectHandle, gWorldMap->requestedMarkerSequence);
    }
    if ((UiWindow_PreparePendingEntryResultFlags() & 1) == 0) {
        gWorldMap->backgroundSoundPlayerHandle = EventAudio_LoadMidi(0x26);
        WAIT(SndPlayer_FinishArchiveLoad(gWorldMap->backgroundSoundPlayerHandle));
    }
    WorldMap_ResetMarkerToCurrentArea();
    {
        s32 savedAreaId = SaveData_GetByteVariable(0x16);
        WorldMap_ResetCursorToArea(savedAreaId, SaveData_GetByteVariable(0x16));
    }
    Task_SetPostCallback(self, WorldMap_UpdateEffectTransformsAndTextPosition);
    self->taskCallback(2);
    if (gWorldMap->backgroundSoundPlayerHandle != 0) {
        SndPlayer_Start(gWorldMap->backgroundSoundPlayerHandle, 0);
    }
    WAIT(FileEntry_AreAllDone());
    FileEntry_SetReadChunkSize(0x800);
}
