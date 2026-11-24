#include "types.h"

extern void OS_DisableMainExArena(void);
extern void OS_Init(void);
extern void OS_SetIrqStackWarningOffset(u32 a);
extern void func_0201eeb4(void);
extern void func_02008544(void);
extern void OS_InitAlarm(void);
extern void func_02008ad0(void);
extern void func_02003348(void);
extern void func_0200334c(void);
extern void func_02003500(void);
extern void OS_EnableIrqMask(u32 a);
extern void FS_Init(u32 a);
extern void Pad_Init(void);
extern void Pad_Update(void);
extern void func_020034cc(u32 a);
extern void SndPlayer_InitSystem(void);
extern void Touch_Init(void);
extern void func_0208668c(void);
extern void func_02113d2c(void);
extern void func_02113e64(void);
extern u32 GXi_DmaId;
extern u8 data_02125a24[];

void func_0201d8b4(void)
{
    OS_DisableMainExArena();
    OS_Init();
    OS_SetIrqStackWarningOffset(0x40);
    func_0201eeb4();
    func_02008544();
    OS_InitAlarm();
    func_02008ad0();
    func_02003348();
    GXi_DmaId = 3;
    func_0200334c();
    func_02003500();
    *(vu32 *)0x04001000 &= ~0x10000;
    OS_EnableIrqMask(1);
    *(vu16 *)0x04000208;
    *(vu16 *)0x04000208 = 1;
    FS_Init(2);
    Pad_Init();
    Pad_Update();
    func_020034cc(1);
    SndPlayer_InitSystem();
    Touch_Init();
    data_02125a24[0] = 0;
    data_02125a24[1] = 0;
    func_0208668c();
    func_02113d2c();
    func_02113e64();
}
