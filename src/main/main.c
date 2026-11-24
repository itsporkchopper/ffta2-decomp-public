#include "types.h"

extern void func_0201d8b4(void);
extern void func_02040630(u32);
extern void func_0201d9b0(void);
extern void func_0201e0ac(u32);
extern void func_02041e44(void *, u32);
extern void OS_SetIrqFunction(u32, void *);
extern void AudioStream_Init(void);
extern void func_0201f5bc(void);
extern void func_0201d8a4(void);
extern void func_0201d990(void);
extern void Scene_InitTasks(void);
extern void func_0201d968(void);
extern void G3X_Reset(void);
extern void Pad_Update(void);
extern void Touch_Update(void);
extern void func_02113d8c(void);
extern void Task_RunAll(u32, u32);
extern void SoftReset_Update(void);
extern void func_0201e25c(u32);
extern void func_0201d6c0(void);
extern u32 gFrameCounter;
extern char abs_00000000[];

void main(void) {
    func_0201d8b4();
    func_02040630(0);
    func_0201d9b0();
    func_0201e0ac(0x100);
    func_02041e44((void *)abs_00000000, 1);
    OS_SetIrqFunction(1, func_0201d6c0);
    AudioStream_Init();
    func_0201f5bc();
    func_0201d8a4();
    func_0201d990();
    Scene_InitTasks();
    func_0201d968();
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
