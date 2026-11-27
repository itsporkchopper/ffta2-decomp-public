#include "types.h"

typedef struct {
    u8 pad0[8];
    u32 w8;
} Self;

extern s32 FileEntry_AreAllDone(void);
extern s32 EventAudio_IsStreamActive(void);
extern void FileEntry_SetReadChunkSize(u32);
extern void MenuUnitList_InitializeRuntime(void);
extern s32 Scene_PollSharedResourceLoads(void);
extern void Efx_InitializeSceneRuntimeThunk(void);
extern s32 PartyMenu_StepSceneLifecycle(void);
extern void MenuUnitList_ReleaseSceneResources(void);

void PartyMenu_StepSceneOverlay(Self *self) {
    switch (self->w8) {
    case 3:
        if (FileEntry_AreAllDone() == 0) return;
        if (EventAudio_IsStreamActive() == 0) {
            FileEntry_SetReadChunkSize(0x40000);
        } else {
            FileEntry_SetReadChunkSize(0x1000);
        }
        MenuUnitList_InitializeRuntime();
        self->w8 = 5;
        return;
    case 5:
        if (Scene_PollSharedResourceLoads() == 0) return;
        Efx_InitializeSceneRuntimeThunk();
        self->w8 = 6;
        return;
    case 6:
        self->w8 = PartyMenu_StepSceneLifecycle();
        return;
    case 4:
        MenuUnitList_ReleaseSceneResources();
        self->w8 = 1;
        return;
    }
}
