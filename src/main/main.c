#include "types.h"

extern void System_InitCoreServices(void);
extern void func_02040630(u32);
extern void Task_ResetListPointers(void);
extern void func_0201e0ac(u32);
extern void Overlay_LoadById(void *, u32);
extern void OS_SetIrqFunction(u32, void *);
extern void AudioStream_Init(void);
extern void func_0201f5bc(void);
extern void Graphics_InitHardware(void);
extern void System_InitApplicationServices(void);
extern void Scene_InitTasks(void);
extern void Graphics_EnableDisplays(void);
extern void G3X_Reset(void);
extern void Pad_Update(void);
extern void Touch_Update(void);
extern void func_02113d8c(void);
extern void Task_RunAll(u32, u32);
extern void SoftReset_Update(void);
extern void func_0201e25c(u32);
extern void System_HandleVBlank(void);
extern u32 gFrameCounter;
extern char abs_00000000[];

void main(void) {
    System_InitCoreServices();
    func_02040630(0);
    Task_ResetListPointers();
    func_0201e0ac(0x100);
    Overlay_LoadById((void *)abs_00000000, 1);
    OS_SetIrqFunction(1, System_HandleVBlank);
    AudioStream_Init();
    func_0201f5bc();
    Graphics_InitHardware();
    System_InitApplicationServices();
    Scene_InitTasks();
    Graphics_EnableDisplays();
    for (;;) {
        G3X_Reset();
        Pad_Update();
        Touch_Update();
        func_02113d8c();
        Task_RunAll(0, 0);
        SoftReset_Update();
        gFrameCounter++;
        func_0201e25c(1);
    }
}
