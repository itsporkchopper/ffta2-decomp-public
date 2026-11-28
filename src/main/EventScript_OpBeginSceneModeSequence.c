#include "event_script_opcode.h"
extern void EventScript_SetSceneMode(u32);
extern void Battle_RenumberUnits(void);
extern void EventScript_SetResumeCommandOffset(u32);
extern u32 EventScript_PeekQueuedScript(void);
extern void EventScript_SetResumeQueuedScriptId(u32);
extern void EventScript_SetSceneResumeFlag(u32);
extern void MapCursor_SetSuspended(u32);
extern void EventScript_RequestInputFadeOutResourceCleanup(void);
extern void EventScript_GetSceneMode(void);
extern u32 EventScript_BeginSceneModeSequence(void);
s32 EventScript_OpBeginSceneModeSequence(EventScriptContext *opcodeContext, u8 *command)
{
    u32 *scriptView = (u32 *)opcodeContext;
    EventScript_SetSceneMode(command[2]);
    if (command[2] == 2) {
        Battle_RenumberUnits();
        EventScript_SetResumeCommandOffset(scriptView[4]);
        EventScript_SetResumeQueuedScriptId((u16)EventScript_PeekQueuedScript());
        EventScript_SetSceneResumeFlag(0);
        MapCursor_SetSuspended(0);
        return 0x23;
    }
    if (command[2] == 0x10) {
        EventScript_RequestInputFadeOutResourceCleanup();
        return 0x24;
    }
    EventScript_GetSceneMode();
    scriptView[7] = EventScript_BeginSceneModeSequence();
    scriptView[2] = (u32)EventScript_SetSceneMode;
    if (scriptView[7] != 0) return 0x14;
    EventScript_SetSceneMode(((u8 *)scriptView)[0xc]);
    scriptView[2] = 0;
    ((u8 *)scriptView)[0xc] = 0;
    return 0x10;
}
