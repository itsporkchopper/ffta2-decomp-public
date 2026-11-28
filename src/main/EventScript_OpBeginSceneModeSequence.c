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
s32 EventScript_OpBeginSceneModeSequence(EventScriptContext *opcodeContext, u8 *p)
{
    u32 *o = (u32 *)opcodeContext;
    EventScript_SetSceneMode(p[2]);
    if (p[2] == 2) {
        Battle_RenumberUnits();
        EventScript_SetResumeCommandOffset(o[4]);
        EventScript_SetResumeQueuedScriptId((u16)EventScript_PeekQueuedScript());
        EventScript_SetSceneResumeFlag(0);
        MapCursor_SetSuspended(0);
        return 0x23;
    }
    if (p[2] == 0x10) {
        EventScript_RequestInputFadeOutResourceCleanup();
        return 0x24;
    }
    EventScript_GetSceneMode();
    o[7] = EventScript_BeginSceneModeSequence();
    o[2] = (u32)EventScript_SetSceneMode;
    if (o[7] != 0) return 0x14;
    EventScript_SetSceneMode(((u8 *)o)[0xc]);
    o[2] = 0;
    ((u8 *)o)[0xc] = 0;
    return 0x10;
}
