#include "types.h"

extern void System_InitCoreServices(void);
extern void SpriteResource_SetArchiveIndexLookupBaseWord(u32);
extern void Task_ResetListPointers(void);
extern void CallbackQueue_Initialize(u32);
extern void Overlay_LoadById(void *, u32);
extern void OS_SetIrqFunction(u32, void *);
extern void AudioStream_Init(void);
extern void FileEntry_Initialize(void);
extern void Graphics_InitHardware(void);
extern void System_InitApplicationServices(void);
extern void Scene_InitTasks(void);
extern void Graphics_EnableDisplays(void);
extern void G3X_Reset(void);
extern void Pad_Update(void);
extern void Touch_Update(void);
extern void Sleep_ProcessPendingRequest(void);
extern void Task_RunAll(u32, u32);
extern void SoftReset_Update(void);
extern void Graphics_RequestSwapAndWaitForVBlankCount(u32);
extern void System_HandleVBlank(void);
extern u32 gFrameCounter;
extern char abs_00000000[];

void main(void) {
    System_InitCoreServices();
    SpriteResource_SetArchiveIndexLookupBaseWord(0);
    Task_ResetListPointers();
    CallbackQueue_Initialize(0x100);
    Overlay_LoadById((void *)abs_00000000, 1);
    OS_SetIrqFunction(1, System_HandleVBlank);
    AudioStream_Init();
    FileEntry_Initialize();
    Graphics_InitHardware();
    System_InitApplicationServices();
    Scene_InitTasks();
    Graphics_EnableDisplays();
    for (;;) {
        G3X_Reset();
        Pad_Update();
        Touch_Update();
        Sleep_ProcessPendingRequest();
        Task_RunAll(0, 0);
        SoftReset_Update();
        gFrameCounter++;
        Graphics_RequestSwapAndWaitForVBlankCount(1);
    }
}
