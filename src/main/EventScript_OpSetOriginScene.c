#include "event_script_opcode.h"
extern u32 Battle_GetContext(void);
extern void Battle_SetActorPaletteTintMode(s32);
extern s32 EventScript_GetDefaultOriginSceneId(void);
extern void EventScript_SetOriginSceneSelector(u32);
extern void EventScript_SetOriginSceneId(s32);
extern void Battle_StartActorResourceRefreshTask(void);
extern void Battle_IsActorResourceRefreshTaskAbsent(void);
s32 EventScript_OpSetOriginScene(EventScriptContext *opcodeContext, u8 *command)
{
    u32 *scriptView = (u32 *)opcodeContext;
    s32 r;
    if (Battle_GetContext() != 0) Battle_SetActorPaletteTintMode(0);
    switch (command[2]) {
    case 2: r = 2; break;
    case 3: r = 5; break;
    case 4: r = 4; break;
    case 5: r = 6; break;
    case 6: r = 8; break;
    case 8: r = 3; break;
    case 9: r = 9; break;
    case 11: r = 10; break;
    case 10: r = 3; break;
    case 0xff: r = EventScript_GetDefaultOriginSceneId(); break;
    }
    EventScript_SetOriginSceneSelector(command[2]);
    EventScript_SetOriginSceneId(r);
    if (r != 2) return 0x10;
    Battle_StartActorResourceRefreshTask();
    scriptView[7] = (u32)Battle_IsActorResourceRefreshTaskAbsent;
    return 0x15;
}
