#include "types.h"

typedef struct { u8 pad[0xb0]; s32 f; } StaffRollSoundPlayerAccess;
typedef struct { StaffRollSoundPlayerAccess *soundPlayer; u32 b; u32 c; u32 d; } StaffRollContextAccess;
typedef struct { u8 pad[8]; s32 state; } StaffRollTaskAccess;
extern StaffRollContextAccess gStaffRoll;
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void Graphics_ConfigureDisplayLayout(s32 a);
extern void GraphicsHeap_Init(s32 a);
extern void Scene_InitializeUiResources(s32 a);
extern void Scene_BeginSharedResourceLoads(s32 a);
extern void StaffRoll_LoadResources(void);
extern void Sound_UnloadCommonBanks(s32 a);
extern s32 Scene_PollSharedResourceLoads(void);
extern void Efx_InitializeSceneRuntime(void);
extern void Scene_StartRuntimeTasks(s32 a);
extern u32 EventAudio_LoadMidi(s32 a);
extern s32 SndPlayer_FinishArchiveLoad(u32 a);
extern void StaffRoll_CreateWindow(void);
extern s32 StaffRoll_IsWindowDone(void);
extern void SndPlayer_UnloadArchive(void *a);
extern void Sound_RequestCommonBanks(s32 a);
extern s32 Sound_FinishCommonBankLoads(s32 a);
extern void Scene_StopRuntimeTasks(void);
extern void Efx_ReleaseSceneRuntimeResources(void);
extern void Scene_ReleaseUiResources(void);
extern void UiTexture_ReleaseAll(void);
extern void UiResource_ReleaseAllLoadRequests(void);
extern void Scene_NoopUiCleanup(void);
extern void GraphicsHeap_Shutdown(void);

void StaffRoll_StateStep(StaffRollTaskAccess *self)
{
    StaffRollContextAccess *context = &gStaffRoll;
    switch (self->state) {
    case 3:
        MI_CpuFill8(context, 0, 0x10);
        Graphics_ConfigureDisplayLayout(6);
        GraphicsHeap_Init(10);
        Scene_InitializeUiResources(10);
        Scene_BeginSharedResourceLoads(10);
        StaffRoll_LoadResources();
        Sound_UnloadCommonBanks(7);
        self->state = 4;
        break;
    case 4:
        if (Scene_PollSharedResourceLoads() == 0) return;
        Efx_InitializeSceneRuntime();
        Scene_StartRuntimeTasks(0);
        context->soundPlayer = (StaffRollSoundPlayerAccess *)EventAudio_LoadMidi(0x11);
        self->state = 5;
        break;
    case 5:
        if (SndPlayer_FinishArchiveLoad((u32)context->soundPlayer) == 0) return;
        StaffRoll_CreateWindow();
        self->state = 6;
        break;
    case 6:
        if (StaffRoll_IsWindowDone() != 0) self->state = 7;
        break;
    case 7:
        if (context->soundPlayer->f != 0) return;
        SndPlayer_UnloadArchive(context->soundPlayer);
        context->soundPlayer = 0;
        Sound_RequestCommonBanks(5);
        self->state = 8;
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
        self->state = 1;
        break;
    case 0:
    case 1:
    case 2:
        break;
    }
}
