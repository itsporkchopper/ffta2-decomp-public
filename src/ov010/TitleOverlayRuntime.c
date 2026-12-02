#include "task.h"
#include "pad.h"
#include "ui_object.h"

typedef struct {
    u8 unknown0[0x18];
    u32 layoutResource;
    void *imageGroupWindow;
    void *menuWindow;
    void *imageControlWindow;
    void *binaryChoiceWindow;
    void *languageChoiceWindow;
    u8 unknown30[0xec - 0x30];
    s32 menuSelectionIndex;
    s32 binaryChoiceIndex;
    s32 languageChoiceIndex;
    s32 linkedSaveChoiceAvailable;
    s32 saveDirectoryChoiceAvailable;
    s32 fourthMenuChoiceAvailable;
    s32 imageGroupOpacityWeight;
    s32 menuOpacityWeight;
    void *soundPlayer;
    u8 effectMatrix[0x30];
    s32 timeoutCounter;
} TitleOverlayContext;

TitleOverlayContext *gTitle;

extern void *UiElement_FindById(void *elementStorage, u32 elementId);
extern void UiElement_SetOpacityWeightWithChildren(void *element, u32 opacityWeight);
extern void SaveMenu_ReleaseWorkBufferAndBackupLock(void *ioState);
extern s32 Language_GetResourceIndex(void);
extern void Graphics_RequestScreenFadeFromFlags(s32 flags, s32 duration, s32 transitionMode);
extern void UiObj_SetVisible(void *object, u32 visible);
extern void SndPlayer_FadeVolume(void *player, s32 duration, s32 targetVolume);


extern UiLayoutHeader *UiElements_BuildFromLayout(void *storageArg, u32 resourceArg, u32 layoutId, void *parentObject);
extern void UiObj_SetRect(void *object, s32 x, s32 y, u32 width, u32 height);
extern void UiObj_ShowTree(void *treeCursor);
extern void UiElement_UpdateImagePolygonIds(void *element);
extern u32 Stub_ReturnZero(void *a, u32 b);

u32 Title_HandleImageGroupWindowMessage(u8 *window, u32 *message)
{
    switch (*message) {
    case 1: {
        UiLayoutHeader *layoutRect;
        u32 layoutResource = gTitle->layoutResource;
        if (window == 0) {
            layoutRect = 0;
        } else {
            layoutRect = UiElements_BuildFromLayout(&((UiObj *)window)->elementStorage, layoutResource, 0, window);
        }
        UiObj_SetRect(window, layoutRect->originX, layoutRect->originY, layoutRect->width, layoutRect->height);
        UiObj_ShowTree(window);
        break;
    }
    case 8: {
        UiElement *element = UiElement_FindById(&((UiObj *)window)->elementStorage, 0);
        UiElement_SetOpacityWeightWithChildren(element, gTitle->imageGroupOpacityWeight & 0xff);
        UiElement_UpdateImagePolygonIds(element);
        break;
    }
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}

#pragma push

typedef struct {
    UiObj base;
    u8 hitRects[1];
} TitleChoiceWindowAccess;

extern const u16 gTitleMenuChoiceElementIds[12];
#define SET(id, v) UiElement_SetVisibleWithChildren(UiElement_FindById(&window->base.elementStorage, id), v)
extern void UiElement_SetAssociatedImagesUseUiPolygonIds(void *element, u32 useUiPolygonIds);
extern void UiElement_SetVisibleWithChildren(void *element, u32 visible);
extern void HitRects_Init(void *hitRects);
extern void HitRects_Add(void *a, void *b, u32 c);

#pragma opt_lifetimes off
u32 Title_HandleMenuWindowMessage(TitleChoiceWindowAccess *window, u32 *message)
{
    s32 i;
    UiElement *element;
    switch (*message) {
    case 1: {
        UiLayoutHeader *layoutRect;
        s32 hitRect[4];
        u32 layoutResource = gTitle->layoutResource;
        if (window == 0) {
            layoutRect = 0;
        } else {
            layoutRect = UiElements_BuildFromLayout(&window->base.elementStorage, layoutResource, 1, window);
        }
        UiObj_SetRect(window, layoutRect->originX, layoutRect->originY, layoutRect->width, layoutRect->height);
        HitRects_Init(window->hitRects);
        i = 0;
        goto cond1;
    body1: {
            UiElement *element = UiElement_FindById(&window->base.elementStorage, gTitleMenuChoiceElementIds[i]);
            UiElement_SetAssociatedImagesUseUiPolygonIds(element, 1);
            hitRect[0] = window->base.x + element->x;
            hitRect[1] = window->base.y + element->y;
            hitRect[2] = element->widthBits + (window->base.x + element->x);
            hitRect[3] = element->heightBits + (window->base.y + element->y);
            HitRects_Add(window->hitRects, hitRect, 1);
        }
        i++;
    cond1:
        if (i < 5) goto body1;
        UiObj_ShowTree(window);
        break;
    }
    case 8: {
        if (gTitle->menuSelectionIndex == 0) {
            SET(1, 0);
            SET(3, 1);
            SET(5, 0);
            SET(0x25, 0);
        } else {
            SET(1, 1);
            SET(3, 0);
            SET(5, 0);
            SET(0x25, 0);
        }
        if (gTitle->menuSelectionIndex == 1) {
            SET(0xb, 0);
            SET(0x11, 0);
            if (gTitle->saveDirectoryChoiceAvailable == 1) {
                SET(0xd, 1);
                SET(0x29, 0);
            } else {
                SET(0xd, 0);
                SET(0x29, 1);
            }
        } else {
            if (gTitle->saveDirectoryChoiceAvailable == 1) {
                SET(0xb, 1);
                SET(0x11, 0);
            } else {
                SET(0xb, 0);
                SET(0x11, 1);
            }
            SET(0xd, 0);
            SET(0x29, 0);
        }
        if (gTitle->menuSelectionIndex == 2) {
            SET(0x14, 0);
            SET(0x1a, 0);
            if (gTitle->linkedSaveChoiceAvailable == 1) {
                SET(0x16, 1);
                SET(0x2d, 0);
            } else {
                SET(0x16, 0);
                SET(0x2d, 1);
            }
        } else {
            if (gTitle->linkedSaveChoiceAvailable == 1) {
                SET(0x14, 1);
                SET(0x1a, 0);
            } else {
                SET(0x14, 0);
                SET(0x1a, 1);
            }
            SET(0x16, 0);
            SET(0x2d, 0);
        }
        if (gTitle->menuSelectionIndex == 3) {
            SET(0x1d, 0);
            SET(0x23, 0);
            if (gTitle->fourthMenuChoiceAvailable == 1) {
                SET(0x1f, 1);
                SET(0x31, 0);
            } else {
                SET(0x1f, 0);
                SET(0x31, 1);
            }
        } else {
            if (gTitle->fourthMenuChoiceAvailable == 1) {
                SET(0x1d, 1);
                SET(0x23, 0);
            } else {
                SET(0x1d, 0);
                SET(0x23, 1);
            }
            SET(0x1f, 0);
            SET(0x31, 0);
        }
        if (gTitle->menuSelectionIndex == 4) {
            SET(0x3e, 0);
            SET(0x40, 1);
            SET(0x44, 0);
            SET(0x46, 0);
        } else {
            SET(0x3e, 1);
            SET(0x40, 0);
            SET(0x44, 0);
            SET(0x46, 0);
        }
        i = 0;
        goto cond8;
    body8: {
            element = UiElement_FindById(&window->base.elementStorage, gTitleMenuChoiceElementIds[i]);
            UiElement_SetOpacityWeightWithChildren(element, gTitle->menuOpacityWeight & 0xff);
            UiElement_UpdateImagePolygonIds(element);
        }
        i++;
    cond8:
        if (i < 5) goto body8;
        break;
    }
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}

#undef SET
#pragma pop





u32 Title_HandleBinaryChoiceWindowMessage(TitleChoiceWindowAccess *window, u32 *message)
{
    switch (*message) {
    case 1: {
        UiLayoutHeader *layoutRect;
        u16 choiceElementIds[2];
        s32 hitRect[4];
        s32 i;
        u32 layoutResource = gTitle->layoutResource;
        if (window == 0) {
            layoutRect = 0;
        } else {
            layoutRect = UiElements_BuildFromLayout(&window->base.elementStorage, layoutResource, 3, window);
        }
        choiceElementIds[0] = gTitleMenuChoiceElementIds[5];
        choiceElementIds[1] = gTitleMenuChoiceElementIds[6];
        UiObj_SetRect(window, layoutRect->originX, layoutRect->originY, layoutRect->width, layoutRect->height);
        HitRects_Init(window->hitRects);
        i = 0;
        goto cond;
    body: {
            UiElement *element = UiElement_FindById(&window->base.elementStorage, choiceElementIds[i]);
            UiElement_SetAssociatedImagesUseUiPolygonIds(element, 1);
            hitRect[0] = window->base.x + element->x;
            hitRect[1] = window->base.y + element->y;
            hitRect[2] = element->widthBits + (window->base.x + element->x);
            hitRect[3] = element->heightBits + (window->base.y + element->y);
            HitRects_Add(window->hitRects, hitRect, 1);
        }
        i++;
    cond:
        if (i < 2) goto body;
        UiObj_ShowTree(window);
        break;
    }
    case 8: {
        UiElement *element;
        element = UiElement_FindById(&window->base.elementStorage, 1);
        if (gTitle->binaryChoiceIndex == 0) {
            UiElement_SetVisibleWithChildren(element, 0);
        } else {
            UiElement_SetVisibleWithChildren(element, 1);
        }
        element = UiElement_FindById(&window->base.elementStorage, 3);
        if (gTitle->binaryChoiceIndex == 0) {
            UiElement_SetVisibleWithChildren(element, 1);
        } else {
            UiElement_SetVisibleWithChildren(element, 0);
        }
        element = UiElement_FindById(&window->base.elementStorage, 8);
        if (gTitle->binaryChoiceIndex == 1) {
            UiElement_SetVisibleWithChildren(element, 0);
        } else {
            UiElement_SetVisibleWithChildren(element, 1);
        }
        element = UiElement_FindById(&window->base.elementStorage, 10);
        if (gTitle->binaryChoiceIndex == 1) {
            UiElement_SetVisibleWithChildren(element, 1);
        } else {
            UiElement_SetVisibleWithChildren(element, 0);
        }
        element = UiElement_FindById(&window->base.elementStorage, 0);
        UiElement_SetOpacityWeightWithChildren(element, gTitle->menuOpacityWeight & 0xff);
        UiElement_UpdateImagePolygonIds(element);
        element = UiElement_FindById(&window->base.elementStorage, 7);
        UiElement_SetOpacityWeightWithChildren(element, gTitle->menuOpacityWeight & 0xff);
        UiElement_UpdateImagePolygonIds(element);
        break;
    }
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}




#define SET(id, v) UiElement_SetVisibleWithChildren(UiElement_FindById(&window->base.elementStorage, id), v)
#define BR(id) w = UiElement_FindById(&window->base.elementStorage, id); UiElement_SetOpacityWeightWithChildren(w, gTitle->menuOpacityWeight & 0xff); UiElement_UpdateImagePolygonIds(w)

u32 Title_HandleLanguageChoiceWindowMessage(TitleChoiceWindowAccess *window, u32 *message)
{
    switch (*message) {
    case 1: {
        UiLayoutHeader *layoutRect;
        u16 choiceElementIds[3];
        s32 hitRect[4];
        s32 i;
        u32 layoutResource = gTitle->layoutResource;
        if (window == 0) {
            layoutRect = 0;
        } else {
            layoutRect = UiElements_BuildFromLayout(&window->base.elementStorage, layoutResource, 4, window);
        }
        choiceElementIds[0] = gTitleMenuChoiceElementIds[7];
        choiceElementIds[1] = gTitleMenuChoiceElementIds[8];
        choiceElementIds[2] = gTitleMenuChoiceElementIds[9];
        SET(0xe, 0);
        SET(0x10, 0);
        UiObj_SetRect(window, layoutRect->originX, layoutRect->originY, layoutRect->width, layoutRect->height);
        HitRects_Init(window->hitRects);
        i = 0;
        goto cond1;
    body1: {
            UiElement *element = UiElement_FindById(&window->base.elementStorage, choiceElementIds[i]);
            UiElement_SetAssociatedImagesUseUiPolygonIds(element, 1);
            hitRect[0] = window->base.x + element->x;
            hitRect[1] = window->base.y + element->y;
            hitRect[2] = element->widthBits + (window->base.x + element->x);
            hitRect[3] = element->heightBits + (window->base.y + element->y);
            HitRects_Add(window->hitRects, hitRect, 1);
        }
        i++;
    cond1:
        if (i < 3) goto body1;
        UiObj_ShowTree(window);
        break;
    }
    case 8: {
        UiElement *w;
        if (gTitle->languageChoiceIndex == 0) {
            SET(1, 0);
            SET(3, 1);
        } else {
            SET(1, 1);
            SET(3, 0);
        }
        if (gTitle->languageChoiceIndex == 1) {
            SET(0x1b, 0);
            SET(0x1d, 1);
        } else {
            SET(0x1b, 1);
            SET(0x1d, 0);
        }
        if (gTitle->languageChoiceIndex == 2) {
            SET(0x28, 0);
            SET(0x2a, 1);
        } else {
            SET(0x28, 1);
            SET(0x2a, 0);
        }
        BR(0);
        BR(0xd);
        BR(0x1a);
        BR(0x27);
        break;
    }
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}

#undef BR
#undef SET



extern void UiImage_SetOpacityWeight(void *image, u32 opacityWeight);
extern void UiImage_UpdatePolygonId(void *image);

u32 Title_HandleImageControlWindowMessage(u8 *window, u32 *message)
{
    switch (*message) {
    case 1: {
        UiLayoutHeader *layoutRect;
        u32 layoutResource = gTitle->layoutResource;
        if (window == 0) {
            layoutRect = 0;
        } else {
            layoutRect = UiElements_BuildFromLayout(&((UiObj *)window)->elementStorage, layoutResource, 2, window);
        }
        UiObj_SetRect(window, layoutRect->originX, layoutRect->originY, layoutRect->width, layoutRect->height);
        UiObj_ShowTree(window);
        break;
    }
    case 8: {
        UiElement *element = UiElement_FindById(&((UiObj *)window)->elementStorage, 0);
        UiImage_SetOpacityWeight(element, gTitle->menuOpacityWeight & 0xff);
        UiImage_UpdatePolygonId(element);
        element->flagsWord |= UI_ELEMENT_FLAG_VISIBLE;
        break;
    }
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}

typedef struct {
    u8 pad[0xdc];
} TitleSaveDirectoryBlockStorage;

extern s32 SaveMenu_ReadDirectoryBlocks(void *task, void *directoryBlocksOut, void *backupLockIdAddress);
extern s32 SaveMenu_GetLatestDirectoryIndex(void *directoryBlocks);
extern s32 SaveMenu_ValidateDirectoryBlock(void *directoryBlock, u32 err);
extern s32 SaveMenu_FindSlotPayloadIndex(void *directoryBlock, u32 saveSlotIndex);

u32 Title_CheckSaveDirectoryAvailability(void *scene, void *ioState)
{
    TitleSaveDirectoryBlockStorage directoryCopies[2];
    TitleSaveDirectoryBlockStorage *directory;
    s32 slotZeroPayloadIndex, slotOnePayloadIndex;
    u32 unavailable;

    if (SaveMenu_ReadDirectoryBlocks(scene, directoryCopies, ioState) == 1) {
        return 1;
    }
    directory = &directoryCopies[SaveMenu_GetLatestDirectoryIndex(directoryCopies)];
    if (SaveMenu_ValidateDirectoryBlock(directory, 0) == 0) {
        return 1;
    }
    slotZeroPayloadIndex = SaveMenu_FindSlotPayloadIndex(directory, 0);
    slotOnePayloadIndex = SaveMenu_FindSlotPayloadIndex(directory, 1);
    unavailable = 1;
    if (slotZeroPayloadIndex >= 0) {
        unavailable = 0;
    }
    if (slotOnePayloadIndex >= 0) {
        unavailable = 0;
    }
    return unavailable;
}

typedef struct {
    u8 pad[7];
    s8 linkedPayloadIndex;
    u8 pad8[0x26 - 8];
    s8 b26;
    u8 pad27[0x2c - 0x27];
} TitleSaveSlotAccess;

typedef struct {
    u8 pad[0x2c];
    TitleSaveSlotAccess slots[4];
    u8 padend[0xdc - 0x2c - 4 * 0x2c];
} TitleSaveDirectoryAccess;

extern s32 SaveMenu_AllocateWorkBufferAndProbeBackup(void *a);
extern void *SaveMenu_GetWorkBuffer(void);
extern s32 SaveMenu_ReadAndDecodeMainPayload(void *task, void *idx, void *buf, void *backupLockIdAddress);
extern s32 SaveMenu_ReadAndDecodeSecondaryPayload(void *task, void *idx, void *buf, void *backupLockIdAddress);

u32 Title_CheckLinkedSavePayloads(void *scene, void *ioState)
{
    u8 *saveWorkBuffer;
    TitleSaveDirectoryAccess *directory;
    TitleSaveSlotAccess *slotRecord;
    s32 slotIndex;

    if (SaveMenu_AllocateWorkBufferAndProbeBackup(ioState) == 0) {
        return 1;
    }
    saveWorkBuffer = SaveMenu_GetWorkBuffer();
    if (SaveMenu_ReadDirectoryBlocks(scene, saveWorkBuffer, ioState) == 1) {
        return 1;
    }
    directory = (TitleSaveDirectoryAccess *)saveWorkBuffer + SaveMenu_GetLatestDirectoryIndex(saveWorkBuffer);
    if (SaveMenu_ValidateDirectoryBlock(directory, 0) == 0) {
        return 1;
    }
    slotIndex = SaveMenu_FindSlotPayloadIndex(directory, 2);
    if (slotIndex < 0) {
        return 1;
    }
    slotRecord = &directory->slots[slotIndex];
    if (SaveMenu_ReadAndDecodeMainPayload(scene, slotIndex, saveWorkBuffer + 0x1b8, ioState) != 0) {
        return 1;
    }
    if (slotRecord->linkedPayloadIndex < 0) {
        return 1;
    }
    if (SaveMenu_ReadAndDecodeSecondaryPayload(scene, slotRecord->linkedPayloadIndex, saveWorkBuffer + 0x35c0, ioState) != 0) {
        return 1;
    }
    if (slotRecord->b26 != 2) {
        return 1;
    }
    return 0;
}

extern void SaveData_PausePlayTime(void);
extern void SaveData_ResumePlayTime(void);
extern void SaveMenu_SetExtraSceneSaveConfirmationFlag(s32 enabled);

void Title_ProbeSaveAvailability(void *scene, u32 *outLinkedProbePassed, u32 *outDirectoryProbePassed)
{
    u32 ioState;

    SaveData_PausePlayTime();
    *outLinkedProbePassed = 0;
    *outDirectoryProbePassed = 0;
    SaveMenu_SetExtraSceneSaveConfirmationFlag(0);
    if (Title_CheckLinkedSavePayloads(scene, &ioState) == 0) {
        *outLinkedProbePassed = 1;
        SaveMenu_SetExtraSceneSaveConfirmationFlag(1);
    }
    if (Title_CheckSaveDirectoryAvailability(scene, &ioState) == 0) {
        *outDirectoryProbePassed = 1;
    }
    SaveMenu_ReleaseWorkBufferAndBackupLock(&ioState);
    SaveData_ResumePlayTime();
}

u32 Title_GetLanguageChoiceIndex(void)
{
    switch (Language_GetResourceIndex()) {
    case 0:
        return 0;
    case 1:
        return 0;
    case 2:
        return 1;
    case 3:
        return 2;
    default:
        return 0;
    }
}

extern void Title_ApplyLanguageChoice(u32 choiceIndex)
{
    switch (choiceIndex) {
    case 1:
        Language_SetResourceIndex(2);
        break;
    case 2:
        Language_SetResourceIndex(3);
        break;
    case 0:
        Language_SetResourceIndex(0);
        break;
    }
}

typedef struct {
    u8 pad[0xc];
    void (*yieldToScheduler)(s32);
} TitleTaskYieldContextPrefix;

extern char gTitleDslResourceName[];
extern char gTitleWinSys1TextureName[];
extern char gTitleWinTitleTextureName[];
extern char gTitleWinMiskTextureName[];

extern s32 FileEntry_AreAllDone(void);
extern void FileEntry_SetReadChunkSize(u32 readChunkSize);
extern u8 *Mem_AllocFromHeap(s32 heapId, s32 size, s32 unusedParameter, s32 fromFront);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern s32 Language_GetLeadingByteOne(void);
extern s32 Language_GetLeadingByteZero(void);
extern void Graphics_ConfigureDisplayLayout(s32 layoutMode);
extern void Bg_ConfigureSubLayout(s32 mode);
extern void GraphicsHeap_Init(s32 mode);
extern void Scene_InitializeUiResources(s32 uiResourceMode);
extern void Efx_InitializeSceneRuntime(void);
extern void Scene_UpdateUiTask(void);
extern void Scene_DrawUiTask(void);
extern void GraphicsTransferQueue_FreeDeferredSourcesTask(void);
extern void Scene3D_SetupProjection(void);
extern void Efx_UpdateFrameTask(void);
extern void Graphics_SubmitFrameCommandsTask(void);
extern void UiDsl_InitLoadDescriptor(void *descriptor);
extern u32 UiDsl_SubmitLoadDescriptor(void *descriptor);
extern u32 UiTexture_GetOrLoad(s32 a, void *name, s32 c, s32 d);
extern s32 UiResource_AreLoadsComplete(void);
extern void MenuGraphics_ResetSubDisplay(void);
extern void MenuGraphics_BeginResourceLoad(void *handle, s32 entryIndex, s32 allocationCategory);
extern s32 MenuGraphics_FinishResourceLoad(void *palette);
extern s32 MenuGraphics_FinishCharacterLoad(void *characters);
extern s32 MenuGraphics_FinishTilemapLoad(void *tilemap);
extern void MenuGraphics_QueueSubBgPalette(void *palette);
extern void MenuGraphics_QueueSubBgCharacters(void *characters, s32 bgIndex);
extern void MenuGraphics_QueueSubBgTilemap(void *tilemap, s32 bgIndex);
extern s32 MenuGraphics_PollPaletteTransfer(void *palette);
extern s32 MenuGraphics_PollCharacterTransfer(void *characters);
extern s32 MenuGraphics_PollTilemapTransfer(void *tilemap);
extern u32 EventAudio_LoadMidi(s32 midiEntryId);
extern s32 SndPlayer_FinishArchiveLoad(u32 player);
extern u32 UiObj_Create(s32 objectStorage, s32 size, void *handlerAddress, s32 initMessage);

#define Q ((u8 *)gTitle)
#define W32(o) (*(s32 *)(Q + (o)))
#define WAIT(c) for (;;) { if (c) break; ((TitleTaskYieldContextPrefix *)self)->yieldToScheduler(1); }

void Title_Initialize(u8 *self)
{
    struct { u32 loadContextAddress; u8 *resourceName; u8 fileHeapSelector, firstTexturePreloadSelector, secondTexturePreloadSelector, thirdTexturePreloadSelector; } loadDescriptor;
    s32 linkedProbeResult, directoryProbeResult;
    u8 *contextBytes;

    WAIT(FileEntry_AreAllDone());
    FileEntry_SetReadChunkSize(0x40000);
    gTitle = (TitleOverlayContext *)Mem_AllocFromHeap(6, sizeof(*gTitle), 3, 1);
    MI_CpuFill8(gTitle, 0, sizeof(*gTitle));
    Graphics_RequestScreenFadeFromFlags(1, 0, 0);
    Title_ProbeSaveAvailability(self, (u32 *)&linkedProbeResult, (u32 *)&directoryProbeResult);
    W32(0xf8) = linkedProbeResult;
    W32(0xfc) = directoryProbeResult;
    W32(0x100) = directoryProbeResult;
    if (Language_GetLeadingByteOne() != 0) {
        W32(0x100) = 0;
        W32(0xf8) = 0;
    }
    if (Language_GetLeadingByteZero() != 0) {
        W32(0x100) = 0;
    }
    W32(0xec) = 0;
    if (W32(0xfc) == 1) {
        W32(0xec) = 1;
    }
    if (W32(0xf8) == 1) {
        W32(0xec) = 2;
    }
    W32(0xf0) = 0;
    W32(0xf4) = Title_GetLanguageChoiceIndex();
    Graphics_ConfigureDisplayLayout(5);
    Bg_ConfigureSubLayout(5);
    GraphicsHeap_Init(9);
    Scene_InitializeUiResources(9);
    Efx_InitializeSceneRuntime();
    W32(0) = (s32)Task_Create(6, (u32)Scene_UpdateUiTask, 0, 0xa9);
    W32(4) = (s32)Task_Create(6, (u32)Scene_DrawUiTask, 0, 0xad);
    W32(8) = (s32)Task_Create(6, (u32)GraphicsTransferQueue_FreeDeferredSourcesTask, 0, 0xb0);
    W32(0xc) = (s32)Task_Create(6, (u32)Scene3D_SetupProjection, 0, 0xab);
    W32(0x10) = (s32)Task_Create(6, (u32)Efx_UpdateFrameTask, 0, 0xa8);
    W32(0x14) = (s32)Task_Create(6, (u32)Graphics_SubmitFrameCommandsTask, 0, 0xac);
    UiDsl_InitLoadDescriptor(&loadDescriptor);
    loadDescriptor.resourceName = gTitleDslResourceName;
    loadDescriptor.fileHeapSelector = 1;
    loadDescriptor.firstTexturePreloadSelector = 1;
    loadDescriptor.secondTexturePreloadSelector = 2;
    loadDescriptor.thirdTexturePreloadSelector = 3;
    W32(0x18) = UiDsl_SubmitLoadDescriptor(&loadDescriptor);
    UiTexture_GetOrLoad(0, gTitleWinSys1TextureName, 2, 0);
    UiTexture_GetOrLoad(0, gTitleWinTitleTextureName, 2, 0);
    UiTexture_GetOrLoad(0, gTitleWinMiskTextureName, 2, 0);
    WAIT(UiResource_AreLoadsComplete());
    MenuGraphics_ResetSubDisplay();
    contextBytes = Q;
    MI_CpuFill8(contextBytes + 0x30, 0, 0x24);
    *(s32 *)(contextBytes + 0x48) = -1;
    *(s32 *)(contextBytes + 0x4c) = 5;
    contextBytes = Q;
    MI_CpuFill8(contextBytes + 0x9c, 0, 0x28);
    *(s32 *)(contextBytes + 0xb8) = -1;
    *(s32 *)(contextBytes + 0xbc) = 5;
    contextBytes = Q;
    MI_CpuFill8(contextBytes + 0xc4, 0, 0x28);
    *(s32 *)(contextBytes + 0xe0) = -1;
    *(s32 *)(contextBytes + 0xe4) = 5;
    contextBytes = Q;
    MI_CpuFill8(contextBytes + 0x54, 0, 0x24);
    *(s32 *)(contextBytes + 0x70) = -1;
    contextBytes = Q;
    MI_CpuFill8(contextBytes + 0x78, 0, 0x24);
    *(s32 *)(contextBytes + 0x94) = -1;
    MenuGraphics_BeginResourceLoad(Q + 0x30, 0x4a, 2);
    MenuGraphics_BeginResourceLoad(Q + 0x54, 0x4b, 2);
    MenuGraphics_BeginResourceLoad(Q + 0x78, 0x4c, 2);
    MenuGraphics_BeginResourceLoad(Q + 0x9c, 0x4d, 2);
    MenuGraphics_BeginResourceLoad(Q + 0xc4, 0x4e, 2);
    WAIT(MenuGraphics_FinishResourceLoad(Q + 0x30) && MenuGraphics_FinishCharacterLoad(Q + 0x54) && MenuGraphics_FinishCharacterLoad(Q + 0x78) && MenuGraphics_FinishTilemapLoad(Q + 0x9c) && MenuGraphics_FinishTilemapLoad(Q + 0xc4));
    MenuGraphics_QueueSubBgPalette(Q + 0x30);
    MenuGraphics_QueueSubBgCharacters(Q + 0x54, 0);
    MenuGraphics_QueueSubBgCharacters(Q + 0x78, 2);
    MenuGraphics_QueueSubBgTilemap(Q + 0x9c, 0);
    MenuGraphics_QueueSubBgTilemap(Q + 0xc4, 2);
    WAIT(MenuGraphics_PollPaletteTransfer(Q + 0x30) && MenuGraphics_PollCharacterTransfer(Q + 0x54) && MenuGraphics_PollCharacterTransfer(Q + 0x78) && MenuGraphics_PollTilemapTransfer(Q + 0x9c) && MenuGraphics_PollTilemapTransfer(Q + 0xc4));
    W32(0x10c) = EventAudio_LoadMidi(1);
    WAIT(SndPlayer_FinishArchiveLoad(W32(0x10c)));
    W32(0x1c) = UiObj_Create(0, 0x7c, Title_HandleImageGroupWindowMessage, 0);
    W32(0x20) = UiObj_Create(0, 0x1c0, Title_HandleMenuWindowMessage, 0);
    W32(0x24) = UiObj_Create(0, 0x7c, Title_HandleImageControlWindowMessage, 0);
    W32(0x28) = UiObj_Create(0, 0x1c0, Title_HandleBinaryChoiceWindowMessage, 0);
    W32(0x2c) = UiObj_Create(0, 0x1c0, Title_HandleLanguageChoiceWindowMessage, 0);
    UiObj_SetVisible((void *)W32(0x1c), 0);
    UiObj_SetVisible((void *)W32(0x20), 0);
    UiObj_SetVisible((void *)W32(0x24), 0);
    UiObj_SetVisible((void *)W32(0x28), 0);
    UiObj_SetVisible((void *)W32(0x2c), 0);
    WAIT(FileEntry_AreAllDone());
    FileEntry_SetReadChunkSize(0x800);
}

#undef WAIT
#undef W32
#undef Q

typedef struct {
    u8 pad[0xc];
    void (*yieldCallback)(s32);
} Self;


extern void UiObj_RequestDestroy(u32 object);
extern s32 UiObj_TestRegistryAbsence(u32 targetAddress);
extern void MenuGraphics_ReleaseSubBgPalette(void *palette, s32 clearPalette);
extern void MenuGraphics_ReleaseSubBgCharacters(void *characters, s32 bgIndex, s32 clearVram);
extern void MenuGraphics_ReleaseSubBgTilemap(void *tilemap, s32 bgIndex, s32 clearVram);
extern void Efx_ReleaseSceneRuntimeResources(void);
extern void Scene_ReleaseUiResources(void);
extern void UiResource_FreeLoadedData(u32 resourceData);
extern void UiTexture_ReleaseAll(void);
extern void UiResource_ReleaseAllLoadRequests(void);
extern void Scene_NoopUiCleanup(void);
extern void SndPlayer_UnloadArchive(u32 player);
extern void Mem_Free(void *ptr);
extern void GraphicsHeap_Shutdown(void);

#define Q ((u8 *)gTitle)
#define W32(o) (*(s32 *)(Q + (o)))
#define WAITH(o) { u32 h = W32(o); for (;;) { if (UiObj_TestRegistryAbsence(h)) break; ((Self *)self)->yieldCallback(1); } }

void Title_Shutdown(u8 *self)
{
    s32 i;

    UiObj_RequestDestroy(W32(0x1c));
    UiObj_RequestDestroy(W32(0x20));
    UiObj_RequestDestroy(W32(0x24));
    UiObj_RequestDestroy(W32(0x28));
    UiObj_RequestDestroy(W32(0x2c));
    WAITH(0x1c);
    WAITH(0x20);
    WAITH(0x24);
    WAITH(0x28);
    WAITH(0x2c);
    i = 0;
    goto cond;
body:
    Task_Kill((TaskRecord *)((u32 *)Q)[i]);
    i++;
cond:
    if (i < 6) goto body;
    MenuGraphics_ReleaseSubBgPalette(Q + 0x30, 1);
    MenuGraphics_ReleaseSubBgCharacters(Q + 0x54, 0, 1);
    MenuGraphics_ReleaseSubBgCharacters(Q + 0x78, 2, 1);
    MenuGraphics_ReleaseSubBgTilemap(Q + 0x9c, 0, 1);
    MenuGraphics_ReleaseSubBgTilemap(Q + 0xc4, 2, 1);
    Efx_ReleaseSceneRuntimeResources();
    Scene_ReleaseUiResources();
    UiResource_FreeLoadedData(W32(0x18));
    UiTexture_ReleaseAll();
    UiResource_ReleaseAllLoadRequests();
    Scene_NoopUiCleanup();
    SndPlayer_FadeVolume((void *)W32(0x10c), 2, 0);
    ((Self *)self)->yieldCallback(2);
    SndPlayer_UnloadArchive(W32(0x10c));
    Mem_Free(Q);
    GraphicsHeap_Shutdown();
}

#undef WAITH
#undef W32
#undef Q

typedef struct {
    u32 pad[3];
    void (*callback)(int);
} TitleSceneCallbackAccess;

extern s32 Title_CreateEffectInstanceHandle(u8 sequenceResourceIndex, void *b, u32 spriteAlphaMultiplierAddress);
extern void EfxCommon_TryStartSequence(s32 a, u8 b);
extern void MTX_Identity43_(void *);
extern void MTX_TransApply43(void *, void *, s32, s32, s32);
extern void MTX_ScaleApply43(void *, void *, s32, s32, s32);
extern s32 Efx_IsHandleSequenceActive(s32 handle, u32 selector);

s32 Title_StartEffectSequenceAndWait(TitleSceneCallbackAccess *scene, u32 handleSelector, u32 sequenceIndex, s32 countdown)
{
    s32 effectHandle = Title_CreateEffectInstanceHandle(handleSelector, gTitle->effectMatrix, 0);
    EfxCommon_TryStartSequence(effectHandle, sequenceIndex);
    for (;;) {
        MTX_Identity43_(gTitle->effectMatrix);
        MTX_TransApply43(gTitle->effectMatrix, gTitle->effectMatrix, 0, 0, -100);
        MTX_ScaleApply43(gTitle->effectMatrix, gTitle->effectMatrix, 0x1000, 0x1000, 0x1000);
        if (Efx_IsHandleSequenceActive(effectHandle, sequenceIndex) == 0) break;
        scene->callback(1);
        if (countdown == 0) continue;
        if (--countdown == 0) break;
    }
    return effectHandle;
}


void Title_AdvanceTimeoutCounter(TaskRecord *task)
{
    gTitle->timeoutCounter++;
    if (gTitle->timeoutCounter >= 0x1824) {
        gTitle->timeoutCounter = 0x1824;
    }
}

#pragma push
#pragma opt_lifetimes off




extern void NNS_SndSetMasterVolume(u32);
extern void GXx_SetMasterBrightness_(u32, u32);
extern void Title_SkipInitialEffects(void);
extern s32 Graphics_IsLastRequestedScreenFadeComplete(void);
extern s32 System_ProbeAndGetBackupInitializationResult(void);
extern void SaveMenu_ShowTerminalMessage(TitleSceneCallbackAccess *task, u32 messageId);
extern s32 Title_ShouldPlayInitialEffects(void);
extern void Efx_RequestHandleRelease(s32);
extern void SndPlayer_Start(void *, u32);
extern void HitRects_Unregister(u32);

extern u32 Touch_GetFlags(void);
extern void HitRects_Register(void *);
extern s32 Touch_GetPos(u8 *, u8 *);
extern s32 HitRects_FindAt(void *, u32, u32, u32);
extern void Sound_PlayMenuEffect(u32);
extern void Sound_PlayMenuExtEffect(u32);

extern void SndPlayer_Stop(void *);
extern void FileEntry_SetBackupActivityMarker(u32);
extern s32 SaveMenu_ProbeBackupCapacity(u16 *);
extern s32 SaveMenu_WriteBackupBlocking(u32, u16 *, u8 *, u32, u32);
extern void OS_ReleaseLockID(u32);
extern void Title_SetInitialEventChoiceIndex(s32);
extern void Obj_ShowMessageAndWaitForClose(TitleSceneCallbackAccess *task, u32 messageId, u32 yPlacementOperand, u32 backgroundQuadEnabled, u32 initialDelayTicks, u32 titleSelector, u32 textControllerAdvanceFlags);
extern s32 Obj_RunMessagePromptAndCompareChoice(TitleSceneCallbackAccess *task, u32 messageId, u32 yPlacementOperand, u32 useFramelessStyle, u32 backgroundQuadEnabled, u32 openSoundSuppressionFlags);
extern void System_ShowAgbCartridgeCompatibilityMessageOnce(TitleSceneCallbackAccess *task, u32 b);

s32 Title_Main(TitleSceneCallbackAccess *scene)
{
    struct { u32 touchFlags; u8 touchY; u8 touchX; u16 buf36; u16 buf38; u8 key[5]; } touchInput;
    s32 menuTouchConfirmIndex;
    s32 menuSelectionIndex;
    s32 binaryTouchConfirmIndex;
    s32 languageTouchConfirmIndex;
    s32 done;
    s32 effectHandle;
    u32 binaryTouchFlags;
    u32 languageTouchFlags;
    void *inputWindow;
    s32 binaryChoiceIndex;
    s32 languageChoiceIndex;
    s32 touchStartedOutside;
    s32 idleIterationCount;
    u32 keys;
    s32 one;
    s32 i;
    s32 selectionBlocked;
    s32 r;

    Title_Initialize((u8 *)scene);
    NNS_SndSetMasterVolume(0x7f);
    GXx_SetMasterBrightness_(0x400006c, 0);
    Task_SetPreCallback((TaskRecord *)scene, Title_AdvanceTimeoutCounter);
    menuSelectionIndex = gTitle->menuSelectionIndex;
    binaryChoiceIndex = gTitle->binaryChoiceIndex;
    languageChoiceIndex = gTitle->languageChoiceIndex;
    menuTouchConfirmIndex = menuSelectionIndex;
    binaryTouchConfirmIndex = binaryChoiceIndex;
    languageTouchConfirmIndex = languageChoiceIndex;
    done = 0;
    if (*(u32 *)0x027ffc20 != 0) {
        Title_SkipInitialEffects();
    }
    do {
        Graphics_RequestScreenFadeFromFlags(0x20, 0x1e, 0);
        one = 1;
        for (;;) {
            if (Graphics_IsLastRequestedScreenFadeComplete() != 0) break;
            scene->callback(one);
        }
        r = System_ProbeAndGetBackupInitializationResult();
        if (r != 0 && r != 2) {
            SaveMenu_ShowTerminalMessage(scene, r == 0x400 ? 0x90a7 : 0x90ab);
        }
        if (Title_ShouldPlayInitialEffects() != 0) {
            Efx_RequestHandleRelease(Title_StartEffectSequenceAndWait(scene, 2, 1, 0));
            scene->callback(8);
            Efx_RequestHandleRelease(Title_StartEffectSequenceAndWait(scene, 4, 1, 0));
            scene->callback(8);
            Title_SkipInitialEffects();
        }
        gTitle->timeoutCounter = 0;
        SndPlayer_FadeVolume(gTitle->soundPlayer, 1, 0x64);
        SndPlayer_Start(gTitle->soundPlayer, 0);
        Efx_RequestHandleRelease(Title_StartEffectSequenceAndWait(scene, 3, 1, 0));
        gTitle->imageGroupOpacityWeight = 0;
        gTitle->menuOpacityWeight = 0;
        UiObj_SetVisible(gTitle->imageGroupWindow, 1);
        Graphics_RequestScreenFadeFromFlags(0x10, 0x1e, 0);
        i = 0;
        one = 1;
        goto l1c;
l1b:
        gTitle->imageGroupOpacityWeight = i;
        scene->callback(one);
        i++;
l1c:
        if (i <= 0x1f) goto l1b;
        effectHandle = Title_StartEffectSequenceAndWait(scene, 1, 1, 0x63);
        UiObj_SetVisible(gTitle->menuWindow, 1);
        UiObj_SetVisible(gTitle->imageControlWindow, 1);
        i = 0;
        one = 1;
        goto l2c;
l2b:
        gTitle->menuOpacityWeight = i;
        scene->callback(one);
        i++;
l2c:
        if (i <= 0x1f) goto l2b;
        idleIterationCount = 0;
        HitRects_Unregister(0);
        for (;;) {
            keys = Pad_GetPressed();
            touchInput.touchFlags = Touch_GetFlags();
            inputWindow = gTitle->menuWindow;
            HitRects_Register((u8 *)inputWindow + 0x7c);
            if (touchInput.touchFlags != 0 && Touch_GetPos(&touchInput.touchX, &touchInput.touchY) != 0) {
                if (touchInput.touchFlags & 1) {
                    r = HitRects_FindAt((u8 *)inputWindow + 0x7c, touchInput.touchX, touchInput.touchY, 1);
                    idleIterationCount = 0;
                    if (r != -1) {
                        menuSelectionIndex = r;
                    }
                    if (gTitle->menuSelectionIndex != menuSelectionIndex) {
                        menuTouchConfirmIndex = -1;
                        keys = 0;
                        Sound_PlayMenuEffect(8);
                    }
                } else if (touchInput.touchFlags & 2) {
                    r = HitRects_FindAt((u8 *)inputWindow + 0x7c, touchInput.touchX, touchInput.touchY, 1);
                    idleIterationCount = 0;
                    if (r != -1) {
                        if (r != menuTouchConfirmIndex) {
                            menuSelectionIndex = r;
                            menuTouchConfirmIndex = r;
                            keys = idleIterationCount;
                            goto e0;
                        }
                        keys = 1;
                    }
e0:
                }
            }
            if (keys & 0x40) {
                idleIterationCount = 0;
                menuSelectionIndex--;
                if (menuSelectionIndex < 0) {
                    menuSelectionIndex = 4;
                }
                Sound_PlayMenuEffect(8);
            } else if (keys & 0x80) {
                menuSelectionIndex++;
                if (menuSelectionIndex > 4) {
                    menuSelectionIndex = 0;
                }
                idleIterationCount = 0;
                Sound_PlayMenuEffect(8);
            }
            gTitle->menuSelectionIndex = menuSelectionIndex;
            selectionBlocked = 0;
            if (menuSelectionIndex == 1 && gTitle->saveDirectoryChoiceAvailable == 0) {
                selectionBlocked = 1;
            }
            if (menuSelectionIndex == 2 && gTitle->linkedSaveChoiceAvailable == 0) {
                selectionBlocked = 1;
            }
            if (menuSelectionIndex == 3 && gTitle->fourthMenuChoiceAvailable == 0) {
                selectionBlocked = 1;
            }
            if (keys & 1) {
                if (selectionBlocked == 0) {
                    HitRects_Unregister(0);
                    if (menuSelectionIndex == 0) {
                        inputWindow = gTitle->binaryChoiceWindow;
                        HitRects_Register((u8 *)inputWindow + 0x7c);
                        Sound_PlayMenuEffect(1);
                        UiObj_SetVisible(gTitle->menuWindow, 0);
                        UiObj_SetVisible(gTitle->binaryChoiceWindow, 1);
                        Pad_ClearPressed();
                        scene->callback(1);
                        for (;;) {
                            keys = Pad_GetPressed();
                            binaryTouchFlags = Touch_GetFlags();
                            if (binaryTouchFlags != 0 && Touch_GetPos(&touchInput.touchX, &touchInput.touchY) != 0) {
                                if (binaryTouchFlags & 5) {
                                    r = HitRects_FindAt((u8 *)inputWindow + 0x7c, touchInput.touchX, touchInput.touchY, 1);
                                    idleIterationCount = 0;
                                    if (r != -1) {
                                        binaryChoiceIndex = r;
                                        touchStartedOutside = idleIterationCount;
                                    }
                                    if (binaryTouchFlags & 4) {
                                        if (r != -1) touchStartedOutside = 0; else touchStartedOutside = 1;
                                    }
                                    if (gTitle->binaryChoiceIndex != binaryChoiceIndex) {
                                        binaryTouchConfirmIndex = -1;
                                        keys = 0;
                                        Sound_PlayMenuEffect(8);
                                    }
                                } else if (binaryTouchFlags & 2) {
                                    r = HitRects_FindAt((u8 *)inputWindow + 0x7c, touchInput.touchX, touchInput.touchY, 1);
                                    idleIterationCount = 0;
                                    if (r == -1) {
                                        if (touchStartedOutside != 0) {
                                            keys = 2;
                                        }
                                    } else {
                                        if (r != binaryTouchConfirmIndex) {
                                            binaryChoiceIndex = r;
                                            binaryTouchConfirmIndex = r;
                                            keys = idleIterationCount;
                                            goto ep1;
                                        }
                                        keys = 1;
                                    }
ep1:
                                }
                            }
                            if (keys & 0x40) {
                                binaryChoiceIndex--;
                                if (binaryChoiceIndex < 0) {
                                    binaryChoiceIndex = 1;
                                }
                                idleIterationCount = 0;
                                Sound_PlayMenuEffect(8);
                                binaryTouchConfirmIndex = binaryChoiceIndex;
                            } else if (keys & 0x80) {
                                binaryChoiceIndex++;
                                if (binaryChoiceIndex > 1) {
                                    binaryChoiceIndex = 0;
                                }
                                idleIterationCount = 0;
                                Sound_PlayMenuEffect(8);
                                binaryTouchConfirmIndex = binaryChoiceIndex;
                            }
                            gTitle->binaryChoiceIndex = binaryChoiceIndex;
                            if (keys & 2) {
                                HitRects_Unregister(0);
                                binaryChoiceIndex = 0;
                                binaryTouchConfirmIndex = 0;
                                Sound_PlayMenuEffect(4);
                                UiObj_SetVisible(gTitle->binaryChoiceWindow, binaryChoiceIndex);
                                UiObj_SetVisible(gTitle->menuWindow, 1);
                                idleIterationCount = binaryChoiceIndex;
                                break;
                            } else if (keys & 1) {
                                done = 1;
                                Sound_PlayMenuExtEffect(0xe);
                                break;
                            } else {
                                idleIterationCount++;
                                if (gTitle->timeoutCounter < 0x1824 || idleIterationCount <= 0x1e) {
                                    scene->callback(1);
                                    continue;
                                }
                                break;
                            }
                        }
                    } else if (menuSelectionIndex == 4) {
                        inputWindow = gTitle->languageChoiceWindow;
                        HitRects_Register((u8 *)inputWindow + 0x7c);
                        Sound_PlayMenuEffect(1);
                        UiObj_SetVisible(gTitle->menuWindow, 0);
                        UiObj_SetVisible(gTitle->languageChoiceWindow, 1);
                        Pad_ClearPressed();
                        scene->callback(1);
                        for (;;) {
                            keys = Pad_GetPressed();
                            languageTouchFlags = Touch_GetFlags();
                            if (languageTouchFlags != 0 && Touch_GetPos(&touchInput.touchX, &touchInput.touchY) != 0) {
                                if (languageTouchFlags & 5) {
                                    r = HitRects_FindAt((u8 *)inputWindow + 0x7c, touchInput.touchX, touchInput.touchY, 1);
                                    idleIterationCount = 0;
                                    if (r != -1) {
                                        languageChoiceIndex = r;
                                        touchStartedOutside = idleIterationCount;
                                    }
                                    if (languageTouchFlags & 4) {
                                        if (r != -1) touchStartedOutside = 0; else touchStartedOutside = 1;
                                    }
                                    if (gTitle->languageChoiceIndex != languageChoiceIndex) {
                                        languageTouchConfirmIndex = -1;
                                        keys = 0;
                                        Sound_PlayMenuEffect(8);
                                    }
                                } else if (languageTouchFlags & 2) {
                                    r = HitRects_FindAt((u8 *)inputWindow + 0x7c, touchInput.touchX, touchInput.touchY, 1);
                                    idleIterationCount = 0;
                                    if (r == -1) {
                                        if (touchStartedOutside != 0) {
                                            keys = 2;
                                        }
                                    } else {
                                        if (r != languageTouchConfirmIndex) {
                                            languageChoiceIndex = r;
                                            languageTouchConfirmIndex = r;
                                            keys = idleIterationCount;
                                            goto ep2;
                                        }
                                        keys = 1;
                                    }
ep2:
                                }
                            }
                            if (keys & 0x40) {
                                languageChoiceIndex--;
                                if (languageChoiceIndex < 0) {
                                    languageChoiceIndex = 2;
                                }
                                idleIterationCount = 0;
                                languageTouchConfirmIndex = languageChoiceIndex;
                                Sound_PlayMenuEffect(8);
                            } else if (keys & 0x80) {
                                languageChoiceIndex++;
                                if (languageChoiceIndex > 2) {
                                    languageChoiceIndex = 0;
                                }
                                idleIterationCount = 0;
                                languageTouchConfirmIndex = languageChoiceIndex;
                                Sound_PlayMenuEffect(8);
                            }
                            gTitle->languageChoiceIndex = languageChoiceIndex;
                            if (keys & 2) {
                                HitRects_Unregister(0);
                                languageChoiceIndex = Title_GetLanguageChoiceIndex();
                                languageTouchConfirmIndex = languageChoiceIndex;
                                Sound_PlayMenuEffect(4);
                                UiObj_SetVisible(gTitle->languageChoiceWindow, 0);
                                UiObj_SetVisible(gTitle->menuWindow, 1);
                                idleIterationCount = 0;
                                break;
                            } else if (keys & 1) {
                                done = 1;
                                Sound_PlayMenuEffect(1);
                                break;
                            } else {
                                idleIterationCount++;
                                if (gTitle->timeoutCounter < 0x1824 || idleIterationCount <= 0x1e) {
                                    scene->callback(1);
                                    continue;
                                }
                                break;
                            }
                        }
                    } else {
                        done = 1;
                        Sound_PlayMenuEffect(1);
                        goto fin;
                    }
                } else {
                    Sound_PlayMenuEffect(0xa);
                }
            }
            if (done != 0) {
                break;
            }
            idleIterationCount++;
            if (gTitle->timeoutCounter < 0x1824 || idleIterationCount <= 0x1e) {
                scene->callback(1);
                continue;
            }
            break;
        }
fin:
        HitRects_Unregister(0);
        SndPlayer_FadeVolume(gTitle->soundPlayer, 0x1e, 0);
        Graphics_RequestScreenFadeFromFlags(1, 0x1e, 0);
        one = 1;
        for (;;) {
            if (Graphics_IsLastRequestedScreenFadeComplete() != 0) break;
            scene->callback(one);
        }
        Efx_RequestHandleRelease(effectHandle);
        SndPlayer_Stop(gTitle->soundPlayer);
        UiObj_SetVisible(gTitle->imageGroupWindow, 0);
        UiObj_SetVisible(gTitle->menuWindow, 0);
        UiObj_SetVisible(gTitle->imageControlWindow, 0);
        UiObj_SetVisible(gTitle->binaryChoiceWindow, 0);
        UiObj_SetVisible(gTitle->languageChoiceWindow, 0);
        scene->callback(1);
        if (done == 0) {
            menuSelectionIndex = 6;
            done = 1;
            gTitle->menuSelectionIndex = menuSelectionIndex;
        }
        if (done != 0) {
            if (menuSelectionIndex == 4) {
                Title_ApplyLanguageChoice(gTitle->languageChoiceIndex);
                FileEntry_SetBackupActivityMarker(1);
                SaveData_PausePlayTime();
                r = SaveMenu_ProbeBackupCapacity(&touchInput.buf36);
                if (r >= 0) {
                    touchInput.key[0] = 0x4c;
                    touchInput.key[1] = 0x41;
                    touchInput.key[2] = 0x4e;
                    touchInput.key[3] = 0x47;
                    touchInput.key[4] = Language_GetResourceIndex();
                    r = SaveMenu_WriteBackupBlocking(0, &touchInput.buf36, touchInput.key, 5, r - 5);
                    OS_ReleaseLockID(touchInput.buf36);
                    touchInput.buf36 = 0;
                    if (r != 0) {
                        Graphics_RequestScreenFadeFromFlags(0x20, 0xf, 0);
                        one = 1;
                        for (;;) {
                            if (Graphics_IsLastRequestedScreenFadeComplete() != 0) break;
                            scene->callback(one);
                        }
                        SaveMenu_ShowTerminalMessage(scene, 0x90a7);
                    }
                } else {
                    Graphics_RequestScreenFadeFromFlags(0x20, 0xf, 0);
                    one = 1;
                    for (;;) {
                        if (Graphics_IsLastRequestedScreenFadeComplete() != 0) break;
                        scene->callback(one);
                    }
                    SaveMenu_ShowTerminalMessage(scene, 0x90ab);
                }
                SaveData_ResumePlayTime();
                FileEntry_SetBackupActivityMarker(0);
            } else if (menuSelectionIndex == 0) {
                Title_SetInitialEventChoiceIndex(gTitle->binaryChoiceIndex);
                if (gTitle->binaryChoiceIndex == 1) {
                    Graphics_RequestScreenFadeFromFlags(0x20, 0xf, 0);
                    one = 1;
                    for (;;) {
                        if (Graphics_IsLastRequestedScreenFadeComplete() != 0) break;
                        scene->callback(one);
                    }
                    Obj_ShowMessageAndWaitForClose(scene, 0xcba5, 0x20, 0, 0, 0, 0);
                    Graphics_RequestScreenFadeFromFlags(0x21, 0xf, 0);
                    one = 1;
                    for (;;) {
                        if (Graphics_IsLastRequestedScreenFadeComplete() != 0) break;
                        scene->callback(one);
                    }
                }
            } else if (menuSelectionIndex == 2) {
                Graphics_RequestScreenFadeFromFlags(0x20, 0xf, 0);
                one = 1;
                for (;;) {
                    if (Graphics_IsLastRequestedScreenFadeComplete() != 0) break;
                    scene->callback(one);
                }
                Sound_PlayMenuEffect(0xb);
                if (Obj_RunMessagePromptAndCompareChoice(scene, 0xcb90, 0x20, 0, 0, 1) != 0) {
                    done = 0;
                }
                if (Title_CheckLinkedSavePayloads(scene, &touchInput.buf38) != 0) {
                    SaveMenu_ShowTerminalMessage(scene, 0x90ab);
                }
                SaveMenu_ReleaseWorkBufferAndBackupLock(&touchInput.buf38);
                Graphics_RequestScreenFadeFromFlags(0x21, 0xf, 0);
                one = 1;
                for (;;) {
                    if (Graphics_IsLastRequestedScreenFadeComplete() != 0) break;
                    scene->callback(one);
                }
            }
        }
    } while (done == 0);
    Task_SetPreCallback((TaskRecord *)scene, 0);
    if (menuSelectionIndex == 0) {
        System_ShowAgbCartridgeCompatibilityMessageOnce(scene, 0x1e);
    }
    Title_Shutdown((u8 *)scene);
    return menuSelectionIndex;
}
#pragma pop

// linker-alias: gTitleWinSys1TextureName gTitleDslResourceName 0x8 .data
// linker-alias: gTitleWinTitleTextureName gTitleDslResourceName 0x14 .data
// linker-alias: gTitleWinMiskTextureName gTitleDslResourceName 0x20 .data
char gTitleDslResourceName[64] =
    "title" "\0\0\0"
    "win_sys_1" "\0\0\0"
    "win_title" "\0\0\0"
    "win_misk" "\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0\0";
