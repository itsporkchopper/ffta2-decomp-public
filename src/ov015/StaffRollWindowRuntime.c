#include "types.h"

typedef struct {
    u8 unknown[0xb0];
    s32 f;
} StaffRollSoundPlayerAccess;

typedef struct {
    StaffRollSoundPlayerAccess *soundPlayer;
    u32 backTexture;
    u32 initialTexture;
    u32 windowId;
} StaffRollContextAccess;

StaffRollContextAccess gStaffRoll;

extern char gStaffRollBackTextureName[];
extern u8 gStaffRollInitialTextureName[];
extern u32 UiTexture_GetOrLoad(s32 a, void *name, s32 c, s32 d);

void StaffRoll_LoadResources(void)
{
    gStaffRoll.backTexture = UiTexture_GetOrLoad(0, gStaffRollBackTextureName, 1, 0);
    gStaffRoll.initialTexture = UiTexture_GetOrLoad(0, gStaffRollInitialTextureName, 1, 0);
}

typedef struct StaffRollTaskAccess { u8 pad[8]; s32 state; } StaffRollTaskAccess;
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void Graphics_ConfigureDisplayLayout(s32 layoutMode);
extern void GraphicsHeap_Init(s32 mode);
extern void Scene_InitializeUiResources(s32 uiResourceMode);
extern void Scene_BeginSharedResourceLoads(s32 a);
extern void Sound_UnloadCommonBanks(s32 bankMask);
extern s32 Scene_PollSharedResourceLoads(void);
extern void Efx_InitializeSceneRuntime(void);
extern void Scene_StartRuntimeTasks(s32 a);
extern u32 EventAudio_LoadMidi(s32 midiEntryId);
extern s32 SndPlayer_FinishArchiveLoad(u32 player);
void StaffRoll_CreateWindow(void);
s32 StaffRoll_IsWindowDone(void);
extern void SndPlayer_UnloadArchive(void *player);
extern void Sound_RequestCommonBanks(s32 bankMask);
extern s32 Sound_FinishCommonBankLoads(s32 bankMask);
extern void Scene_StopRuntimeTasks(void);
extern void Efx_ReleaseSceneRuntimeResources(void);
extern void Scene_ReleaseUiResources(void);
extern void UiTexture_ReleaseAll(void);
extern void UiResource_ReleaseAllLoadRequests(void);
extern void Scene_NoopUiCleanup(void);
extern void GraphicsHeap_Shutdown(void);

void StaffRoll_StateStep(StaffRollTaskAccess *task)
{
    StaffRollContextAccess *context = &gStaffRoll;
    switch (task->state) {
    case 3:
        MI_CpuFill8(context, 0, 0x10);
        Graphics_ConfigureDisplayLayout(6);
        GraphicsHeap_Init(10);
        Scene_InitializeUiResources(10);
        Scene_BeginSharedResourceLoads(10);
        StaffRoll_LoadResources();
        Sound_UnloadCommonBanks(7);
        task->state = 4;
        break;
    case 4:
        if (Scene_PollSharedResourceLoads() == 0) return;
        Efx_InitializeSceneRuntime();
        Scene_StartRuntimeTasks(0);
        context->soundPlayer = (StaffRollSoundPlayerAccess *)EventAudio_LoadMidi(0x11);
        task->state = 5;
        break;
    case 5:
        if (SndPlayer_FinishArchiveLoad((u32)context->soundPlayer) == 0) return;
        StaffRoll_CreateWindow();
        task->state = 6;
        break;
    case 6:
        if (StaffRoll_IsWindowDone() != 0) task->state = 7;
        break;
    case 7:
        if (context->soundPlayer->f != 0) return;
        SndPlayer_UnloadArchive(context->soundPlayer);
        context->soundPlayer = 0;
        Sound_RequestCommonBanks(5);
        task->state = 8;
        break;
    case 8:
        if (Sound_FinishCommonBankLoads(5) == 0) return;
        Scene_StopRuntimeTasks();
        Efx_ReleaseSceneRuntimeResources();
        Scene_ReleaseUiResources();
        UiTexture_ReleaseAll();
        UiResource_ReleaseAllLoadRequests();
        Scene_NoopUiCleanup();
        GraphicsHeap_Shutdown();
        task->state = 1;
        break;
    case 0:
    case 1:
    case 2:
        break;
    }
}

typedef struct {
    u8 pad0[0x44];
    u32 drawContext;
    u8 pad1[0x7c - 0x48];
    u32 backTexture;
    u32 pageTexture;
    s32 updateCounter;
    s32 holdCountdown;
    s32 phaseCountdown;
    s8 drawRampValue;
    s8 phase;
    s8 sequenceIndex;
    s8 sequenceLimit;
} StaffRollWindowAccess;
typedef struct { s32 type; u32 backTexture; u32 initialTexture; } StaffRollMessageAccess;

// linker-alias: gStaffRollLaterPageTimingThresholdsAndStopSentinel gStaffRollFirstPageFadeInUpdateThreshold 4 .rodata
// linker-alias: gStaffRollLaterPageTimingThresholdsAndStopSentinelUnreferencedData gStaffRollFirstPageFadeInUpdateThreshold 0xd8 .rodata
const s32 gStaffRollFirstPageFadeInUpdateThreshold[55] = {
    300, 780, 1260, 1620, 2100, 2460, 2820, 3240, 3600,
    3960, 4440, 4800, 5160, 5520, 5940, 6300, 6660, 6960,
    7320, 7680, 8040, 8400, 8820, 9180, 9660, 10140, 10440,
    10800, 11160, 11520, 11880, 12240, 12600, 12960, 13320, 13680,
    14040, 14400, 14760, 15120, 15480, 15840, 16200, 16560, 16920,
    17340, 17760, 18240, 18600, 18960, 19320, 19920, 20400, 20400, 20400,
};
extern const s32 gStaffRollLaterPageTimingThresholdsAndStopSentinel[53];
extern u8 gStaffRollTextureNameFormat[];

extern void UiObj_SetRect(StaffRollWindowAccess *self, s32 x, s32 y, s32 width, s32 height);
extern void SndPlayer_Start(u32 player, s32 sequenceId);
extern void Graphics_RequestScreenFadeFromFlags(s32 fadeFlags, s32 fadeDuration, s32 unusedParameter);
extern void UiObj_ShowTree(StaffRollWindowAccess *self);
extern void OS_SPrintf(void *buf, void *fmt, s32 n);
extern void UiTexture_Release(u32 texture);
extern s32 UiTexture_IsLoadRequestInactive(u32 a);
extern void SndPlayer_FadeVolume(u32 player, s32 fadeStepCount, s32 volumePercent);
extern void UiObj_RequestDestroy(StaffRollWindowAccess *self);
extern void UiTexture_DrawIndexedRect(u32 texture, s32 rectIndex, s32 paletteBankIndex, s32 positionX, s32 positionY, s32 depthValue, s32 polygonId, u32 drawContext);
extern void UiTexture_DrawFullTexture(u32 texture, s32 positionX, s32 positionY, s32 depthValue, s32 paletteSlotIndex, s32 polygonId, s32 polygonAlpha, u32 drawContext);
extern s32 Stub_ReturnZero(StaffRollWindowAccess *self, s32 a);

s32 StaffRoll_WindowProc(StaffRollWindowAccess *self, StaffRollMessageAccess *msg)
{
    switch (msg->type) {
    case 1: {
        s32 sequenceIndex;
        self->backTexture = msg->backTexture;
        self->pageTexture = msg->initialTexture;
        UiObj_SetRect(self, 0, 0, 0x100, 0xc0);
        SndPlayer_Start((u32)gStaffRoll.soundPlayer, 0);
        Graphics_RequestScreenFadeFromFlags(0x20, 0x3c, 0);
        self->drawRampValue = 0;
        self->phase = 0;
        self->sequenceIndex = 0;
        self->updateCounter = 0;
        sequenceIndex = 0;
        goto cond;
    body:
        if (gStaffRollFirstPageFadeInUpdateThreshold[sequenceIndex] >= gStaffRollLaterPageTimingThresholdsAndStopSentinel[sequenceIndex]) {
            self->sequenceLimit = sequenceIndex;
            goto done;
        }
        sequenceIndex++;
    cond:
        if (sequenceIndex < 0x36) goto body;
    done:
        UiObj_ShowTree(self);
        break;
    }
    case 8:
        self->updateCounter++;
        switch (self->phase) {
        case 0:
            if (self->updateCounter < gStaffRollFirstPageFadeInUpdateThreshold[self->sequenceIndex]) break;
            self->phase = 1;
            self->holdCountdown = gStaffRollFirstPageFadeInUpdateThreshold[self->sequenceIndex + 1] - gStaffRollFirstPageFadeInUpdateThreshold[self->sequenceIndex] - 0x86;
            self->phaseCountdown = 0x40;
            self->sequenceIndex = self->sequenceIndex + 1;
            break;
        case 1:
            if (self->drawRampValue < 0x1f) self->drawRampValue = self->drawRampValue + 1;
            if (self->drawRampValue < 0x1f) break;
            self->drawRampValue = 0x1f;
            self->phase = 2;
            break;
        case 2:
            if (self->holdCountdown > 0) self->holdCountdown = self->holdCountdown - 1;
            if (self->holdCountdown <= 0) self->phase = 3;
            break;
        case 3:
            if (self->drawRampValue > 0) self->drawRampValue = self->drawRampValue - 1;
            if (self->drawRampValue > 0) break;
            self->drawRampValue = 0;
            if (self->sequenceIndex >= self->sequenceLimit) self->phase = 6;
            else self->phase = 4;
            break;
        case 4: {
            u8 textureName[0x20];
            OS_SPrintf(textureName, gStaffRollTextureNameFormat, self->sequenceIndex + 1);
            UiTexture_Release(self->pageTexture);
            self->pageTexture = UiTexture_GetOrLoad(0, textureName, 1, 0);
            self->phase = 5;
            break;
        }
        case 5:
            if (self->phaseCountdown > 0) self->phaseCountdown = self->phaseCountdown - 1;
            if (self->phaseCountdown > 0) break;
            if (UiTexture_IsLoadRequestInactive(self->pageTexture) != 0) self->phase = 0;
            break;
        case 6:
            UiTexture_Release(self->pageTexture);
            self->phaseCountdown = 0x3c;
            SndPlayer_FadeVolume((u32)gStaffRoll.soundPlayer, 0x3c, 0);
            Graphics_RequestScreenFadeFromFlags(0x21, 0x3c, 0);
            self->phase = 7;
            break;
        case 7:
            if (self->phaseCountdown > 0) self->phaseCountdown = self->phaseCountdown - 1;
            if (self->phaseCountdown > 0) break;
            UiObj_RequestDestroy(self);
            break;
        }
        break;
    case 11: {
        u32 drawContextAddress = self->drawContext;
        if (self->backTexture != 0) {
            UiTexture_DrawIndexedRect(self->backTexture, 0, 0, 0, 0, 0, 0x1c, drawContextAddress);
        }
        if (self->pageTexture != 0 && self->drawRampValue != 0) {
            UiTexture_DrawFullTexture(self->pageTexture, 0, 0, 0, 0, 0x1d, (u8)self->drawRampValue, drawContextAddress);
        }
        break;
    }
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}

extern u32 UiObj_Create(s32 objectStorage, s32 size, void *handlerAddress, void *initMessage);

void StaffRoll_CreateWindow(void)
{
    struct { u32 a; u32 backTexture; u32 initialTexture; } constructorData;
    constructorData.backTexture = gStaffRoll.backTexture;
    constructorData.initialTexture = gStaffRoll.initialTexture;
    gStaffRoll.windowId = UiObj_Create(0, 0x94, StaffRoll_WindowProc, &constructorData);
}

extern s32 UiObj_TestRegistryAbsence(u32 targetAddress);

s32 StaffRoll_IsWindowDone(void)
{
    StaffRollContextAccess *context = &gStaffRoll;
    if (context->windowId != 0) {
        if (UiObj_TestRegistryAbsence(context->windowId) == 0) return 0;
        context->windowId = 0;
    }
    return 1;
}

// linker-alias: gStaffRollInitialTextureName gStaffRollBackTextureName 0xc .data
// linker-alias: gStaffRollTextureNameFormat gStaffRollBackTextureName 0x18 .data
char gStaffRollBackTextureName[64] =
    "sroll_back\0\0"
    "sroll_001\0\0\0"
    "sroll_%03d";
