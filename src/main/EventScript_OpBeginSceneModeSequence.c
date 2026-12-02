#include "event_script_context.h"
extern void EventScript_SetSceneMode(u32);
extern void Battle_RenumberUnits(void);
extern void EventScript_SetResumeCommandOffset(u32);
extern u32 EventScript_PeekQueuedScript(void);
extern void EventScript_SetResumeQueuedScriptId(u32);
extern void EventScript_SetSceneResumeFlag(u32);
extern void MapCursor_SetSuspended(u32);
extern void EventScript_RequestInputFadeOutResourceCleanup(void);
extern u8 EventScript_GetSceneMode(void);
extern void *EventScript_BeginSceneModeSequence(u32 sceneMode);
s32 EventScript_OpBeginSceneModeSequence(EventScriptContext *opcodeContext, u8 *command)
{
    EventScript_SetSceneMode(command[2]);
    if (command[2] == 2) {
        Battle_RenumberUnits();
        EventScript_SetResumeCommandOffset(opcodeContext->commandOffset);
        EventScript_SetResumeQueuedScriptId((u16)EventScript_PeekQueuedScript());
        EventScript_SetSceneResumeFlag(0);
        MapCursor_SetSuspended(0);
        return 0x23;
    }
    if (command[2] == 0x10) {
        EventScript_RequestInputFadeOutResourceCleanup();
        return 0x24;
    }
    opcodeContext->waitPredicate = (EventScriptWaitPredicate)EventScript_BeginSceneModeSequence(EventScript_GetSceneMode());
    opcodeContext->waitValue = (u32)EventScript_SetSceneMode;
    if (opcodeContext->waitPredicate != 0) return 0x14;
    EventScript_SetSceneMode(opcodeContext->waitByte);
    opcodeContext->waitValue = 0;
    opcodeContext->waitByte = 0;
    return 0x10;
}
