#include "types.h"
#pragma opt_strength_reduction off
typedef struct { u8 p[0x12]; u8 f12; u8 q[5]; } E;
extern void WorldMap_ResetMenuSelectionsAndResumeStates(void);
extern void SaveData_SetByteVariable(s32 a, s32 b);
extern void SystemData_LoadTable(s32 a, s32 b);
extern s32 SystemData_PollLoads(void);
extern void SystemData_FreeTable(s32 a);
extern void CallbackQueue_WaitForVBlanks(s32 a);
extern E *SystemData_GetWorldMapNodeDefinition(s32 a);
extern void SaveData_SetFlag(u32 a, s32 b);
void WorldMap_InitializeAreaRouteNodeFlags(void)
{
    E *e;
    s32 i;
    WorldMap_ResetMenuSelectionsAndResumeStates();
    SaveData_SetByteVariable(0x14, 1);
    SystemData_LoadTable(9, -1);
w:
    if (SystemData_PollLoads() == 0) {
        CallbackQueue_WaitForVBlanks(1);
        goto w;
    }
    e = SystemData_GetWorldMapNodeDefinition(0);
    i = 0;
    goto cond;
body:
    SaveData_SetFlag((u16)(i + 0x6a), e[i].f12 == 0 ? 1 : 0);
    i++;
cond:
    if (i < 0x8a) goto body;
    SystemData_FreeTable(9);
}
