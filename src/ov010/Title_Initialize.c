#include "types.h"

typedef struct {
    u8 pad[0xc];
    void (*yieldToScheduler)(s32);
} TitleTaskYieldContextPrefix;

extern u8 *gTitle;
extern u8 gTitleDslResourceName[];
extern u8 gTitleWinSys1TextureName[];
extern u8 gTitleWinTitleTextureName[];
extern u8 gTitleWinMiskTextureName[];

extern s32 FileEntry_AreAllDone(void);
extern void FileEntry_SetReadChunkSize(u32 a);
extern u8 *Mem_AllocFromHeap(s32 a, s32 b, s32 c, s32 d);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void Graphics_RequestScreenFadeFromFlags(s32 a, s32 b, s32 c);
extern void Title_ProbeSaveAvailability(void *self, s32 *a, s32 *b);
extern s32 Language_GetLeadingByteOne(void);
extern s32 Language_GetLeadingByteZero(void);
extern s32 Title_GetLanguageChoiceIndex(void);
extern void Graphics_ConfigureDisplayLayout(s32 a);
extern void Bg_ConfigureSubLayout(s32 a);
extern void GraphicsHeap_Init(s32 a);
extern void Scene_InitializeUiResources(s32 a);
extern void Efx_InitializeSceneRuntime(void);
extern u32 Task_Create(s32 a, void *b, s32 c, s32 d);
extern void Scene_UpdateUiTask(void);
extern void Scene_DrawUiTask(void);
extern void GraphicsTransferQueue_FreeDeferredSourcesTask(void);
extern void Scene3D_SetupProjection(void);
extern void Efx_UpdateFrameTask(void);
extern void Graphics_SubmitFrameCommandsTask(void);
extern void UiDsl_InitLoadDescriptor(void *a);
extern u32 UiDsl_SubmitLoadDescriptor(void *a);
extern u32 UiTexture_GetOrLoad(s32 a, void *b, s32 c, s32 d);
extern s32 UiResource_AreLoadsComplete(void);
extern void MenuGraphics_ResetSubDisplay(void);
extern void MenuGraphics_BeginResourceLoad(void *a, s32 b, s32 c);
extern s32 MenuGraphics_FinishResourceLoad(void *a);
extern s32 MenuGraphics_FinishCharacterLoad(void *a);
extern s32 MenuGraphics_FinishTilemapLoad(void *a);
extern void MenuGraphics_QueueSubBgPalette(void *a);
extern void MenuGraphics_QueueSubBgCharacters(void *a, s32 b);
extern void MenuGraphics_QueueSubBgTilemap(void *a, s32 b);
extern s32 MenuGraphics_PollPaletteTransfer(void *a);
extern s32 MenuGraphics_PollCharacterTransfer(void *a);
extern s32 MenuGraphics_PollTilemapTransfer(void *a);
extern u32 EventAudio_LoadMidi(s32 a);
extern s32 SndPlayer_FinishArchiveLoad(u32 a);
extern u32 UiObj_Create(s32 a, s32 b, void *c, s32 d);
extern void UiObj_SetVisible(u32 a, s32 b);
extern void Title_HandleImageGroupWindowMessage(void);
extern void Title_HandleMenuWindowMessage(void);
extern void Title_HandleImageControlWindowMessage(void);
extern void Title_HandleBinaryChoiceWindowMessage(void);
extern void Title_HandleLanguageChoiceWindowMessage(void);

#define Q (gTitle)
#define W32(o) (*(s32 *)(Q + (o)))
#define WAIT(c) for (;;) { if (c) break; ((TitleTaskYieldContextPrefix *)self)->yieldToScheduler(1); }

void Title_Initialize(u8 *self)
{
    struct { u32 loadContextAddress; u8 *resourceName; u8 fileHeapSelector, firstTexturePreloadSelector, secondTexturePreloadSelector, thirdTexturePreloadSelector; } loadDescriptor;
    s32 linkedProbeResult, directoryProbeResult;
    u8 *contextBytes;

    WAIT(FileEntry_AreAllDone());
    FileEntry_SetReadChunkSize(0x40000);
    Q = Mem_AllocFromHeap(6, 0x144, 3, 1);
    MI_CpuFill8(Q, 0, 0x144);
    Graphics_RequestScreenFadeFromFlags(1, 0, 0);
    Title_ProbeSaveAvailability(self, &linkedProbeResult, &directoryProbeResult);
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
    W32(0) = Task_Create(6, Scene_UpdateUiTask, 0, 0xa9);
    W32(4) = Task_Create(6, Scene_DrawUiTask, 0, 0xad);
    W32(8) = Task_Create(6, GraphicsTransferQueue_FreeDeferredSourcesTask, 0, 0xb0);
    W32(0xc) = Task_Create(6, Scene3D_SetupProjection, 0, 0xab);
    W32(0x10) = Task_Create(6, Efx_UpdateFrameTask, 0, 0xa8);
    W32(0x14) = Task_Create(6, Graphics_SubmitFrameCommandsTask, 0, 0xac);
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
    UiObj_SetVisible(W32(0x1c), 0);
    UiObj_SetVisible(W32(0x20), 0);
    UiObj_SetVisible(W32(0x24), 0);
    UiObj_SetVisible(W32(0x28), 0);
    UiObj_SetVisible(W32(0x2c), 0);
    WAIT(FileEntry_AreAllDone());
    FileEntry_SetReadChunkSize(0x800);
}
