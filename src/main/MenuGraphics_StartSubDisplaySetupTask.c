#include "types.h"
extern struct { u16 h0; u16 h2; u8 b4; u8 b5; } gMenuGraphicsSubDisplaySetupStateStorage;
extern void MI_CpuFill8(void *, s32, s32);
extern void MenuGraphics_RunSubDisplaySetupTask(void);
extern s32 Task_Create(s32, void *, s32, s32);
s32 MenuGraphics_StartSubDisplaySetupTask(s32 a, s32 b, u16 c, u16 d)
{
    MI_CpuFill8(&gMenuGraphicsSubDisplaySetupStateStorage, 0, 6);
    if (a != 0) gMenuGraphicsSubDisplaySetupStateStorage.b4 |= 4;
    if (b != 0) gMenuGraphicsSubDisplaySetupStateStorage.b4 |= 2;
    gMenuGraphicsSubDisplaySetupStateStorage.h0 = c;
    gMenuGraphicsSubDisplaySetupStateStorage.h2 = d;
    return Task_Create(3, MenuGraphics_RunSubDisplaySetupTask, 0x1000, 0xaf);
}
