#include "types.h"

typedef struct { u8 pad[0xc]; void (*cb)(s32); } TaskContextAccess;

typedef struct {
    u8 pad[0x30];
    s32 audioHandle;
} SaveMenuAudioAccess;

extern SaveMenuAudioAccess *gSaveMenu;
extern s8 gSaveMenuReturnSceneId;

extern void SaveMenu_SetOperationStatus(s32 a);
extern void SaveMenu_Initialize(TaskContextAccess *c);
extern void SaveMenu_LoadSlotSummaries(TaskContextAccess *c, s32 *out);
extern void SndPlayer_FadeVolume(s32 a, s32 b, s32 c);
extern void SndPlayer_Start(s32 a, s32 b);
extern void Graphics_RequestScreenFadeFromFlags(s32 a, s32 b, s32 c);
extern s32 Graphics_IsLastRequestedScreenFadeComplete(void);
extern s32 SaveMenu_GetMode(void);
extern u32 SaveMenu_LoadSlot(TaskContextAccess *c);
extern u32 SaveMenu_WriteSlot(TaskContextAccess *c);
extern u32 SaveMenu_RewriteSlotWithFlags(TaskContextAccess *c);
extern void SaveMenu_ShowTerminalMessage(TaskContextAccess *c, u32 a);
extern void SaveMenu_ShowMessageAndSetStatus(TaskContextAccess *c, u32 a);
extern s32 SaveMenu_InitializeBackupStorage(void);
extern void SaveMenu_Shutdown(TaskContextAccess *c);

s8 SaveMenu_Main(TaskContextAccess *taskContext)
{
    s32 summaryResult;
    s32 r;

    SaveMenu_SetOperationStatus(0);
    SaveMenu_Initialize(taskContext);
    SaveMenu_LoadSlotSummaries(taskContext, &summaryResult);
    SndPlayer_FadeVolume(gSaveMenu->audioHandle, 1, 0x64);
    SndPlayer_Start(gSaveMenu->audioHandle, 0);
    Graphics_RequestScreenFadeFromFlags(0x20, 0x1e, 0);
    for (;;) {
        if (Graphics_IsLastRequestedScreenFadeComplete() != 0) break;
        taskContext->cb(1);
    }
    switch (summaryResult) {
    case 0:
        switch (SaveMenu_GetMode()) {
        case 0:
        case 3:
            SaveMenu_LoadSlot(taskContext);
            break;
        case 1:
            SaveMenu_WriteSlot(taskContext);
            break;
        case 2:
            SaveMenu_RewriteSlotWithFlags(taskContext);
            break;
        }
        break;
    case 4:
        SaveMenu_ShowTerminalMessage(taskContext, 0x90ab);
        break;
    case 3:
        SaveMenu_ShowMessageAndSetStatus(taskContext, 0xcb8f);
        r = SaveMenu_InitializeBackupStorage();
        if (r != 0 && r != 2) {
            SaveMenu_ShowTerminalMessage(taskContext, r == 0x400 ? 0x90a7 : 0x90ab);
        }
        if (SaveMenu_GetMode() == 1) {
            SaveMenu_WriteSlot(taskContext);
        }
        break;
    }
    SaveMenu_Shutdown(taskContext);
    return gSaveMenuReturnSceneId;
}
