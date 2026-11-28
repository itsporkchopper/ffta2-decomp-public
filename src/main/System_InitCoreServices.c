#include "types.h"

extern void OS_DisableMainExArena(void);
extern void OS_Init(void);
extern void OS_SetIrqStackWarningOffset(u32 a);
extern void Mem_InitializeDefaultHeaps(void);
extern void OS_InitTick(void);
extern void OS_InitAlarm(void);
extern void OS_InitVAlarm(void);
extern void System_NoopCoreStartupStep(void);
extern void GX_Init(void);
extern void GX_DispOff(void);
extern void OS_EnableIrqMask(u32 a);
extern void FS_Init(u32 a);
extern void Pad_Init(void);
extern void Pad_Update(void);
extern void GX_VBlankIntr(u32 a);
extern void SndPlayer_InitSystem(void);
extern void Touch_Init(void);
extern void Graphics_InitializeFadeState(void);
extern void Sleep_InitializeCallbacks(void);
extern void SaveData_InitializePlayTimeClock(void);
extern u32 GXi_DmaId;
extern u8 gSystemInitZeroedBytePair[];

void System_InitCoreServices(void)
{
    OS_DisableMainExArena();
    OS_Init();
    OS_SetIrqStackWarningOffset(0x40);
    Mem_InitializeDefaultHeaps();
    OS_InitTick();
    OS_InitAlarm();
    OS_InitVAlarm();
    System_NoopCoreStartupStep();
    GXi_DmaId = 3;
    GX_Init();
    GX_DispOff();
    *(vu32 *)0x04001000 &= ~0x10000;
    OS_EnableIrqMask(1);
    *(vu16 *)0x04000208;
    *(vu16 *)0x04000208 = 1;
    FS_Init(2);
    Pad_Init();
    Pad_Update();
    GX_VBlankIntr(1);
    SndPlayer_InitSystem();
    Touch_Init();
    gSystemInitZeroedBytePair[0] = 0;
    gSystemInitZeroedBytePair[1] = 0;
    Graphics_InitializeFadeState();
    Sleep_InitializeCallbacks();
    SaveData_InitializePlayTimeClock();
}
